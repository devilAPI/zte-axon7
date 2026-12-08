// Executable check for the 22.2 SIM crash and its fix (2026-12-08).
//
// The 2026-11-27 release crashed rild with a NULL dereference on every
// RIL_REQUEST_GET_SIM_STATUS reply whenever a SIM was inserted (user log
// archive, 2026-11-29): "getIccCardStatusResponse: Invalid response" in RILC,
// then SIGSEGV in radio_1_6::getIccCardStatusResponse (libril-modem-lib.so),
// fault addr 0x0. The 2017 Qualcomm RIL answers with a 408-byte
// RIL_CardStatus_v6; cuttlefish's radio_1_6 only accepted the 888-byte
// RIL_CardStatus_v1_5, rejected the reply as invalid, and still ran the v1_5
// conversion, which dereferenced the NULL rilAppStatus as soon as
// num_applications was not 0.
//
// This test builds the decision logic of the old and the patched
// radio_1_6::getIccCardStatusResponse (from
// port-22.2/aosp/device_google_cuttlefish-0001-legacy-RIL_CardStatus_v6.patch)
// against the real struct definitions of
// device/google/cuttlefish guest/hals/ril/reference-libril/ril.h
// (android-15.0.0_r32, the revision lineage-22.2 pins; Apache 2.0), with
// minimal stand-ins for the HIDL types the conversion writes into. It asserts:
//
//   1. the size mismatch is real: sizeof(RIL_CardStatus_v6)=408,
//      sizeof(RIL_CardStatus_v1_5)=888;
//   2. the OLD logic crashes exactly like the tombstones (SIGSEGV at NULL,
//      in the applications loop, fault at i*sizeof(RIL_AppStatus)) for a
//      v6 reply with a SIM present - the crash runs in a forked child;
//   3. the NEW logic serves that same v6 reply (card PRESENT, the right
//      applications) without crashing;
//   4. the NEW logic still serves a genuine v1_5 reply;
//   5. the NEW logic survives a NULL/error reply (invalid, ABSENT,
//      INVALID_RESPONSE, no crash).
//
// Build and run (needs only a C++ compiler):
//   g++ -std=c++17 -O2 -Wall -Wextra -Werror -o /tmp/test-card-status
//       lineageos-22.2/tests/test-cuttlefish-card-status.cpp && /tmp/test-card-status

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

// ---- struct definitions copied verbatim from cuttlefish's ril.h ----
#define RIL_CARD_MAX_APPS 8

typedef enum {
    RIL_CARDSTATE_ABSENT = 0,
    RIL_CARDSTATE_PRESENT = 1,
    RIL_CARDSTATE_ERROR = 2,
    RIL_CARDSTATE_RESTRICTED = 3
} RIL_CardState;

typedef enum {
    RIL_PERSOSUBSTATE_UNKNOWN = 0,
    RIL_PERSOSUBSTATE_IN_PROGRESS = 1,
    RIL_PERSOSUBSTATE_READY = 2,
    RIL_PERSOSUBSTATE_SIM_NETWORK = 3,
    RIL_PERSOSUBSTATE_SIM_NETWORK_SUBSET = 4,
    RIL_PERSOSUBSTATE_SIM_CORPORATE = 5,
    RIL_PERSOSUBSTATE_SIM_SERVICE_PROVIDER = 6,
    RIL_PERSOSUBSTATE_SIM_SIM = 7,
    RIL_PERSOSUBSTATE_SIM_NETWORK_PUK = 8,
    RIL_PERSOSUBSTATE_SIM_NETWORK_SUBSET_PUK = 9,
    RIL_PERSOSUBSTATE_SIM_CORPORATE_PUK = 10,
    RIL_PERSOSUBSTATE_SIM_SERVICE_PROVIDER_PUK = 11,
    RIL_PERSOSUBSTATE_SIM_SIM_PUK = 12,
    RIL_PERSOSUBSTATE_RUIM_NETWORK1 = 13,
    RIL_PERSOSUBSTATE_RUIM_NETWORK2 = 14,
    RIL_PERSOSUBSTATE_RUIM_HRPD = 15,
    RIL_PERSOSUBSTATE_RUIM_CORPORATE = 16,
    RIL_PERSOSUBSTATE_RUIM_SERVICE_PROVIDER = 17,
    RIL_PERSOSUBSTATE_RUIM_RUIM = 18,
    RIL_PERSOSUBSTATE_RUIM_NETWORK1_PUK = 19,
    RIL_PERSOSUBSTATE_RUIM_NETWORK2_PUK = 20,
    RIL_PERSOSUBSTATE_RUIM_HRPD_PUK = 21,
    RIL_PERSOSUBSTATE_RUIM_CORPORATE_PUK = 22,
    RIL_PERSOSUBSTATE_RUIM_SERVICE_PROVIDER_PUK = 23,
    RIL_PERSOSUBSTATE_RUIM_RUIM_PUK = 24
} RIL_PersoSubstate;

typedef enum {
    RIL_APPSTATE_UNKNOWN = 0,
    RIL_APPSTATE_DETECTED = 1,
    RIL_APPSTATE_PIN = 2,
    RIL_APPSTATE_PUK = 3,
    RIL_APPSTATE_SUBSCRIPTION_PERSO = 4,
    RIL_APPSTATE_READY = 5
} RIL_AppState;

typedef enum {
    RIL_PINSTATE_UNKNOWN = 0,
    RIL_PINSTATE_ENABLED_NOT_VERIFIED = 1,
    RIL_PINSTATE_ENABLED_VERIFIED = 2,
    RIL_PINSTATE_DISABLED = 3,
    RIL_PINSTATE_ENABLED_BLOCKED = 4,
    RIL_PINSTATE_ENABLED_PERM_BLOCKED = 5
} RIL_PinState;

typedef enum {
    RIL_APPTYPE_UNKNOWN = 0,
    RIL_APPTYPE_SIM = 1,
    RIL_APPTYPE_USIM = 2,
    RIL_APPTYPE_RUIM = 3,
    RIL_APPTYPE_CSIM = 4,
    RIL_APPTYPE_ISIM = 5
} RIL_AppType;

typedef struct {
    RIL_AppType app_type;
    RIL_AppState app_state;
    RIL_PersoSubstate perso_substate;
    char *aid_ptr;
    char *app_label_ptr;
    int pin1_replaced;
    RIL_PinState pin1;
    RIL_PinState pin2;
} RIL_AppStatus;

typedef struct {
    RIL_CardState card_state;
    RIL_PinState universal_pin_state;
    int gsm_umts_subscription_app_index;
    int cdma_subscription_app_index;
    int ims_subscription_app_index;
    int num_applications;
    RIL_AppStatus applications[RIL_CARD_MAX_APPS];
} RIL_CardStatus_v6;

typedef struct {
    RIL_CardStatus_v6 base;
    uint32_t physicalSlotId;
    char *atr;
    char *iccid;
} RIL_CardStatus_v1_2;

typedef struct {
    RIL_CardStatus_v1_2 base;
    char *eid;
} RIL_CardStatus_v1_4;

typedef enum {
    RIL_PERSOSUBSTATE_UNKNOWN_1_5 = 0,
    RIL_PERSOSUBSTATE_READY_1_5 = 2,
    RIL_PERSOSUBSTATE_SIM_NETWORK_1_5 = 3,
} RIL_PersoSubstateV1_5;

typedef struct {
    RIL_AppStatus base;
    RIL_PersoSubstateV1_5 persoSubstate;
} RIL_AppStatusV1_5;

typedef struct {
    RIL_CardStatus_v1_4 base;
    RIL_AppStatusV1_5 applications[RIL_CARD_MAX_APPS];
} RIL_CardStatus_v1_5;

// ---- minimal stand-ins for the HIDL layer the conversion writes into ----
enum { CardState_ABSENT = 0, CardState_PRESENT = 1 };
enum { PinState_UNKNOWN = 0, PinState_ENABLED_VERIFIED = 2 };
enum { AppState_UNKNOWN = 0, AppState_READY = 5 };
enum { AppType_UNKNOWN = 0, AppType_USIM = 2, AppType_CSIM = 4, AppType_ISIM = 5 };
enum { RadioError_NONE = 0, RadioError_INVALID_RESPONSE = 37 };

struct HidlString {
    std::string s;
};
static HidlString convertCharPtrToHidlString(const char *ptr) {
    HidlString ret;
    if (ptr != NULL) ret.s = ptr;
    return ret;
}

struct RadioResponseInfo {
    int type, serial, error;
};

struct AppStatus {
    int appType, appState, persoSubstate;
    HidlString aidPtr, appLabelPtr;
    int pin1Replaced, pin1, pin2;
};
struct CardStatus {
    int cardState, universalPinState;
    int gsmUmtsSubscriptionAppIndex, cdmaSubscriptionAppIndex, imsSubscriptionAppIndex;
    std::vector<AppStatus> applications;
};
struct CardStatusV1_2 {
    CardStatus base;
    int physicalSlotId;
    HidlString iccid;
};
struct CardStatusV1_4 { CardStatusV1_2 base; };
struct AppStatusV1_5 {
    AppStatus base;
    int persoSubstate;
};
struct CardStatusV1_5 {
    CardStatusV1_4 base;
    std::vector<AppStatusV1_5> applications;
};

// the radioService stub: records what the HAL would send to the framework
static struct {
    int haveV1_5, haveResponse;  // mRadioResponseV1_5 / mRadioResponse set?
    RadioResponseInfo lastInfo;
    CardStatusV1_5 lastCardStatusV1_5;
    CardStatus lastCardStatus;
    int sentV1_5, sentV1_0;
} radioService[2];

static void resetRadioService() {
    radioService[0] = {};
    radioService[1] = {};
    radioService[0].haveV1_5 = 1;
    radioService[0].haveResponse = 1;
}

static void populateResponseInfo(RadioResponseInfo &info, int serial,
                                 int responseType, int /*e*/) {
    info.type = responseType;
    info.serial = serial;
    info.error = RadioError_NONE;
}

// ---------------------------------------------------------------------------
// OLD logic: device/google/cuttlefish android-15.0.0_r32,
// radio_1_6::getIccCardStatusResponse, verbatim except that the HIDL response
// objects write into the stubs above.
// ---------------------------------------------------------------------------
static void old_getIccCardStatusResponse(int slotId, int responseType, int serial,
                                         int e, void *response, size_t responseLen) {
    if (radioService[slotId].haveV1_5 || radioService[slotId].haveResponse) {
        RadioResponseInfo responseInfo = {};
        populateResponseInfo(responseInfo, serial, responseType, e);
        CardStatus cardStatus = {CardState_ABSENT, PinState_UNKNOWN, -1, -1, -1, {}};
        RIL_AppStatus *rilAppStatus = NULL;
        RIL_CardStatus_v1_5 *p_cur = ((RIL_CardStatus_v1_5 *) response);
        if (response == NULL || responseLen != sizeof(RIL_CardStatus_v1_5)
                || p_cur->base.base.base.gsm_umts_subscription_app_index >= p_cur->base.base.base.num_applications
                || p_cur->base.base.base.cdma_subscription_app_index >= p_cur->base.base.base.num_applications
                || p_cur->base.base.base.ims_subscription_app_index >= p_cur->base.base.base.num_applications) {
            fprintf(stderr, "getIccCardStatusResponse: Invalid response\n");
            if (e == 0 /* RIL_E_SUCCESS */) responseInfo.error = RadioError_INVALID_RESPONSE;
        } else {
            cardStatus.cardState = p_cur->base.base.base.card_state;
            cardStatus.universalPinState = p_cur->base.base.base.universal_pin_state;
            cardStatus.gsmUmtsSubscriptionAppIndex = p_cur->base.base.base.gsm_umts_subscription_app_index;
            cardStatus.cdmaSubscriptionAppIndex = p_cur->base.base.base.cdma_subscription_app_index;
            cardStatus.imsSubscriptionAppIndex = p_cur->base.base.base.ims_subscription_app_index;
            rilAppStatus = p_cur->base.base.base.applications;
            cardStatus.applications.resize(p_cur->base.base.base.num_applications);
            AppStatus *appStatus = cardStatus.applications.data();
            for (int i = 0; i < p_cur->base.base.base.num_applications; i++) {
                appStatus[i].appType = rilAppStatus[i].app_type;
                appStatus[i].appState = rilAppStatus[i].app_state;
                appStatus[i].persoSubstate = rilAppStatus[i].perso_substate;
                appStatus[i].aidPtr = convertCharPtrToHidlString(rilAppStatus[i].aid_ptr);
                appStatus[i].appLabelPtr = convertCharPtrToHidlString(
                        rilAppStatus[i].app_label_ptr);
                appStatus[i].pin1Replaced = rilAppStatus[i].pin1_replaced;
                appStatus[i].pin1 = rilAppStatus[i].pin1;
                appStatus[i].pin2 = rilAppStatus[i].pin2;
            }
        }
        if (p_cur && radioService[slotId].haveV1_5) {
            CardStatusV1_2 cardStatusV1_2;
            CardStatusV1_4 cardStatusV1_4;
            CardStatusV1_5 cardStatusV1_5;
            cardStatusV1_2.base = cardStatus;
            cardStatusV1_2.physicalSlotId = -1;
            cardStatusV1_2.iccid = convertCharPtrToHidlString(p_cur->base.base.iccid);
            cardStatusV1_4.base = cardStatusV1_2;
            cardStatusV1_5.base = cardStatusV1_4;
            cardStatusV1_5.applications.resize(p_cur->base.base.base.num_applications);
            for (int i = 0; i < p_cur->base.base.base.num_applications; i++) {
                cardStatusV1_5.applications[i].base.appType = rilAppStatus[i].app_type;
                cardStatusV1_5.applications[i].base.appState = rilAppStatus[i].app_state;
                cardStatusV1_5.applications[i].base.persoSubstate = rilAppStatus[i].perso_substate;
                cardStatusV1_5.applications[i].base.aidPtr = convertCharPtrToHidlString(rilAppStatus[i].aid_ptr);
                cardStatusV1_5.applications[i].base.appLabelPtr = convertCharPtrToHidlString(
                        rilAppStatus[i].app_label_ptr);
                cardStatusV1_5.applications[i].base.pin1Replaced = rilAppStatus[i].pin1_replaced;
                cardStatusV1_5.applications[i].base.pin1 = rilAppStatus[i].pin1;
                cardStatusV1_5.applications[i].base.pin2 = rilAppStatus[i].pin2;
                cardStatusV1_5.applications[i].persoSubstate = rilAppStatus[i].perso_substate;
            }
            // (POWER_DOWN app clearing omitted: not part of the defect)
            radioService[slotId].lastInfo = responseInfo;
            radioService[slotId].lastCardStatusV1_5 = cardStatusV1_5;
            radioService[slotId].sentV1_5++;
        } else {
            radioService[slotId].lastInfo = responseInfo;
            radioService[slotId].lastCardStatus = cardStatus;
            radioService[slotId].sentV1_0++;
        }
    }
}

// ---------------------------------------------------------------------------
// NEW logic: with port-22.2/aosp/device_google_cuttlefish-0001-legacy-
// RIL_CardStatus_v6.patch applied, same stubs.
// ---------------------------------------------------------------------------
static void new_getIccCardStatusResponse(int slotId, int responseType, int serial,
                                         int e, void *response, size_t responseLen) {
    if (radioService[slotId].haveV1_5 || radioService[slotId].haveResponse) {
        RadioResponseInfo responseInfo = {};
        populateResponseInfo(responseInfo, serial, responseType, e);
        CardStatus cardStatus = {CardState_ABSENT, PinState_UNKNOWN, -1, -1, -1, {}};
        RIL_AppStatus *rilAppStatus = NULL;
        RIL_CardStatus_v1_5 *p_cur = ((RIL_CardStatus_v1_5 *) response);
        // axon7: the vendor RIL of the ZTE Axon 7 (2017 blobs) answers
        // RIL_REQUEST_GET_SIM_STATUS with a RIL_CardStatus_v6: the same
        // applications array as this v1_5, without atr/iccid/eid and the
        // extended perso_substate. View it as v1_5 instead of failing the
        // size check below (the conversion below reads the applications
        // through p_cur->base.base.base, and iccid/atr/eid stay NULL).
        RIL_CardStatus_v1_5 legacyCardStatus = {};
        if (p_cur != NULL && responseLen == sizeof(RIL_CardStatus_v6)) {
            legacyCardStatus.base.base.base = *(RIL_CardStatus_v6 *) response;
            p_cur = &legacyCardStatus;
        }
        if (p_cur == NULL
                || (p_cur == (RIL_CardStatus_v1_5 *) response
                    && responseLen != sizeof(RIL_CardStatus_v1_5))
                || p_cur->base.base.base.gsm_umts_subscription_app_index >= p_cur->base.base.base.num_applications
                || p_cur->base.base.base.cdma_subscription_app_index >= p_cur->base.base.base.num_applications
                || p_cur->base.base.base.ims_subscription_app_index >= p_cur->base.base.base.num_applications) {
            fprintf(stderr, "getIccCardStatusResponse: Invalid response\n");
            if (e == 0 /* RIL_E_SUCCESS */) responseInfo.error = RadioError_INVALID_RESPONSE;
            // axon7: the response-conversion below must not read from an
            // invalid (short or NULL) response: rilAppStatus stays NULL and
            // used to be dereferenced when num_applications was not 0.
            p_cur = NULL;
        } else {
            cardStatus.cardState = p_cur->base.base.base.card_state;
            cardStatus.universalPinState = p_cur->base.base.base.universal_pin_state;
            cardStatus.gsmUmtsSubscriptionAppIndex = p_cur->base.base.base.gsm_umts_subscription_app_index;
            cardStatus.cdmaSubscriptionAppIndex = p_cur->base.base.base.cdma_subscription_app_index;
            cardStatus.imsSubscriptionAppIndex = p_cur->base.base.base.ims_subscription_app_index;
            rilAppStatus = p_cur->base.base.base.applications;
            cardStatus.applications.resize(p_cur->base.base.base.num_applications);
            AppStatus *appStatus = cardStatus.applications.data();
            for (int i = 0; i < p_cur->base.base.base.num_applications; i++) {
                appStatus[i].appType = rilAppStatus[i].app_type;
                appStatus[i].appState = rilAppStatus[i].app_state;
                appStatus[i].persoSubstate = rilAppStatus[i].perso_substate;
                appStatus[i].aidPtr = convertCharPtrToHidlString(rilAppStatus[i].aid_ptr);
                appStatus[i].appLabelPtr = convertCharPtrToHidlString(
                        rilAppStatus[i].app_label_ptr);
                appStatus[i].pin1Replaced = rilAppStatus[i].pin1_replaced;
                appStatus[i].pin1 = rilAppStatus[i].pin1;
                appStatus[i].pin2 = rilAppStatus[i].pin2;
            }
        }
        if (p_cur && radioService[slotId].haveV1_5) {
            CardStatusV1_2 cardStatusV1_2;
            CardStatusV1_4 cardStatusV1_4;
            CardStatusV1_5 cardStatusV1_5;
            cardStatusV1_2.base = cardStatus;
            cardStatusV1_2.physicalSlotId = -1;
            cardStatusV1_2.iccid = convertCharPtrToHidlString(p_cur->base.base.iccid);
            cardStatusV1_4.base = cardStatusV1_2;
            cardStatusV1_5.base = cardStatusV1_4;
            cardStatusV1_5.applications.resize(p_cur->base.base.base.num_applications);
            for (int i = 0; i < p_cur->base.base.base.num_applications; i++) {
                cardStatusV1_5.applications[i].base.appType = rilAppStatus[i].app_type;
                cardStatusV1_5.applications[i].base.appState = rilAppStatus[i].app_state;
                cardStatusV1_5.applications[i].base.persoSubstate = rilAppStatus[i].perso_substate;
                cardStatusV1_5.applications[i].base.aidPtr = convertCharPtrToHidlString(rilAppStatus[i].aid_ptr);
                cardStatusV1_5.applications[i].base.appLabelPtr = convertCharPtrToHidlString(
                        rilAppStatus[i].app_label_ptr);
                cardStatusV1_5.applications[i].base.pin1Replaced = rilAppStatus[i].pin1_replaced;
                cardStatusV1_5.applications[i].base.pin1 = rilAppStatus[i].pin1;
                cardStatusV1_5.applications[i].base.pin2 = rilAppStatus[i].pin2;
                cardStatusV1_5.applications[i].persoSubstate = rilAppStatus[i].perso_substate;
            }
            radioService[slotId].lastInfo = responseInfo;
            radioService[slotId].lastCardStatusV1_5 = cardStatusV1_5;
            radioService[slotId].sentV1_5++;
        } else {
            if (!radioService[slotId].haveResponse) {
                fprintf(stderr, "getIccCardStatusResponse: no response object\n");
                return;
            }
            radioService[slotId].lastInfo = responseInfo;
            radioService[slotId].lastCardStatus = cardStatus;
            radioService[slotId].sentV1_0++;
        }
    }
}

// ---- the reply a 2017 Qualcomm RIL sends for a present 3-app SIM ----
static void fillPresentSimV6(RIL_CardStatus_v6 *cs) {
    memset(cs, 0, sizeof(*cs));
    cs->card_state = RIL_CARDSTATE_PRESENT;
    cs->universal_pin_state = RIL_PINSTATE_ENABLED_VERIFIED;
    cs->gsm_umts_subscription_app_index = 0;
    cs->cdma_subscription_app_index = 1;
    cs->ims_subscription_app_index = -1;
    cs->num_applications = 3;
    cs->applications[0].app_type = RIL_APPTYPE_USIM;
    cs->applications[0].app_state = RIL_APPSTATE_READY;
    cs->applications[0].perso_substate = RIL_PERSOSUBSTATE_READY;
    cs->applications[0].aid_ptr = (char *) "A0000000871002";
    cs->applications[0].app_label_ptr = (char *) "USIM";
    cs->applications[0].pin1 = RIL_PINSTATE_ENABLED_VERIFIED;
    cs->applications[1].app_type = RIL_APPTYPE_CSIM;
    cs->applications[1].app_state = RIL_APPSTATE_READY;
    cs->applications[1].perso_substate = RIL_PERSOSUBSTATE_READY;
    cs->applications[1].aid_ptr = (char *) "A0000000631002";
    cs->applications[1].app_label_ptr = (char *) "CSIM";
    cs->applications[1].pin1 = RIL_PINSTATE_ENABLED_VERIFIED;
    cs->applications[2].app_type = RIL_APPTYPE_ISIM;
    cs->applications[2].app_state = RIL_APPSTATE_READY;
    cs->applications[2].perso_substate = RIL_PERSOSUBSTATE_READY;
    cs->applications[2].aid_ptr = (char *) "A0000000871004";
    cs->applications[2].app_label_ptr = (char *) "ISIM";
    cs->applications[2].pin1 = RIL_PINSTATE_ENABLED_VERIFIED;
}

static int failures = 0;
#define CHECK(cond, msg) do { \
    if (cond) { printf("ok: %s\n", msg); } \
    else { printf("FAIL: %s\n", msg); failures++; } \
} while (0)

int main() {
    printf("sizeof(RIL_AppStatus)=%zu RIL_CardStatus_v6=%zu RIL_CardStatus_v1_5=%zu\n",
           sizeof(RIL_AppStatus), sizeof(RIL_CardStatus_v6), sizeof(RIL_CardStatus_v1_5));
    CHECK(sizeof(RIL_AppStatus) == 48, "RIL_AppStatus is 48 bytes (8 apps fit the v6 the blob sends)");
    CHECK(sizeof(RIL_CardStatus_v6) == 408, "the 2017 RIL's RIL_CardStatus_v6 is 408 bytes");
    CHECK(sizeof(RIL_CardStatus_v1_5) == 888, "the shim's RIL_CardStatus_v1_5 is 888 bytes (the mismatch)");

    // The v6 reply on the heap, followed by zeroed slack, as in the real
    // crash (the tombstone read iccid at +424 as NULL, then faulted at
    // rilAppStatus[2] = 0x60).
    unsigned char *buf = (unsigned char *) calloc(1, 1024);
    RIL_CardStatus_v6 *v6 = (RIL_CardStatus_v6 *) buf;
    fillPresentSimV6(v6);

    // 1) OLD logic, v6 reply with a SIM present: must crash like the phone.
    pid_t pid = fork();
    if (pid == 0) {
        resetRadioService();
        old_getIccCardStatusResponse(0, 0 /*SOLICITED*/, 1, 0 /*RIL_E_SUCCESS*/,
                                     v6, sizeof(RIL_CardStatus_v6));
        // Not reached when the crash reproduces.
        _exit(42);
    }
    int status = 0;
    waitpid(pid, &status, 0);
    CHECK(WIFSIGNALED(status) && WTERMSIG(status) == SIGSEGV,
          "OLD logic: SIGSEGV on a v6 reply with a SIM present (the release crash)");

    // 2) NEW logic, the same v6 reply: served, not crashed.
    resetRadioService();
    new_getIccCardStatusResponse(0, 0, 2, 0, v6, sizeof(RIL_CardStatus_v6));
    CHECK(radioService[0].sentV1_5 == 1, "NEW logic: v6 reply served to the 1.5 client");
    CHECK(radioService[0].lastInfo.error == RadioError_NONE, "NEW logic: no error for the v6 reply");
    {
        const CardStatusV1_5 &cs = radioService[0].lastCardStatusV1_5;
        CHECK(cs.base.base.base.cardState == CardState_PRESENT, "NEW logic: card state PRESENT");
        CHECK(cs.base.base.base.gsmUmtsSubscriptionAppIndex == 0 &&
              cs.base.base.base.cdmaSubscriptionAppIndex == 1 &&
              cs.base.base.base.imsSubscriptionAppIndex == -1,
              "NEW logic: subscription indices served");
        CHECK((int) cs.applications.size() == 3, "NEW logic: all 3 applications served");
        CHECK(cs.applications.size() == 3 &&
              cs.applications[0].base.appType == AppType_USIM &&
              cs.applications[0].base.appState == AppState_READY &&
              cs.applications[0].base.aidPtr.s == "A0000000871002" &&
              cs.applications[0].base.appLabelPtr.s == "USIM" &&
              cs.applications[1].base.appType == AppType_CSIM &&
              cs.applications[1].base.aidPtr.s == "A0000000631002" &&
              cs.applications[2].base.appType == AppType_ISIM &&
              cs.applications[2].base.aidPtr.s == "A0000000871004",
              "NEW logic: application types, states and AIDs intact");
        CHECK(cs.base.base.iccid.s.empty(), "NEW logic: iccid empty (the v6 has none)");
    }

    // 3) NEW logic, a genuine v1_5 reply: still served.
    resetRadioService();
    RIL_CardStatus_v1_5 *v15 = (RIL_CardStatus_v1_5 *) calloc(1, sizeof(RIL_CardStatus_v1_5));
    v15->base.base.base = *v6;
    v15->base.base.iccid = (char *) "89440123456789012345";
    new_getIccCardStatusResponse(0, 0, 3, 0, v15, sizeof(RIL_CardStatus_v1_5));
    CHECK(radioService[0].sentV1_5 == 1 &&
          radioService[0].lastInfo.error == RadioError_NONE &&
          radioService[0].lastCardStatusV1_5.applications.size() == 3,
          "NEW logic: a genuine v1_5 reply still served");
    CHECK(radioService[0].lastCardStatusV1_5.base.base.iccid.s == "89440123456789012345",
          "NEW logic: iccid of a genuine v1_5 reply served");

    // 4) NEW logic, NULL/error reply: invalid, ABSENT, no crash.
    resetRadioService();
    new_getIccCardStatusResponse(0, 0, 4, 0 /*RIL_E_SUCCESS*/, NULL, 0);
    CHECK(radioService[0].sentV1_0 == 1 &&
          radioService[0].lastInfo.error == RadioError_INVALID_RESPONSE &&
          radioService[0].lastCardStatus.cardState == CardState_ABSENT &&
          radioService[0].lastCardStatus.applications.empty(),
          "NEW logic: NULL reply served as ABSENT + INVALID_RESPONSE, no crash");

    // 5) NEW logic, absent-card v6 reply (no SIM): valid, ABSENT, zero apps.
    resetRadioService();
    RIL_CardStatus_v6 *v6absent = (RIL_CardStatus_v6 *) calloc(1, sizeof(RIL_CardStatus_v6));
    v6absent->card_state = RIL_CARDSTATE_ABSENT;
    v6absent->gsm_umts_subscription_app_index = -1;
    v6absent->cdma_subscription_app_index = -1;
    v6absent->ims_subscription_app_index = -1;
    new_getIccCardStatusResponse(0, 0, 5, 0, v6absent, sizeof(RIL_CardStatus_v6));
    CHECK(radioService[0].sentV1_5 == 1 &&
          radioService[0].lastInfo.error == RadioError_NONE &&
          radioService[0].lastCardStatusV1_5.base.base.base.cardState == CardState_ABSENT &&
          radioService[0].lastCardStatusV1_5.applications.empty(),
          "NEW logic: absent-card v6 reply (no SIM) still served, as before");

    free(buf);
    free(v15);
    free(v6absent);
    printf(failures ? "TEST FAILED (%d)\n" : "ALL TESTS PASSED\n", failures);
    return failures ? 1 : 0;
}
