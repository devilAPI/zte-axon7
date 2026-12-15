// Executable check for the 22.2 "SIM not detected" fix (2026-12-15).
//
// With the rild crash fix of 2026-12-09 the SIM of the 2026-12-12 user log
// archive reached PIN_REQUIRED - the card status is served, the USIM app is
// seen - but no subscription is ever created: Settings shows no SIM, and
// without a subscription there is no way to enter the PIN. The reason is in
// the same legacy RIL_CardStatus_v6 answer that caused the crash: it carries
// no iccid, and Android 15 builds the subscription from the ICCID in the
// card status (SubscriptionManagerService.getIccId -> UiccSlot.mIccIds ->
// IccCardStatus.iccid; areUiccAppsEnabledOnCard logs "UICC app disabled on
// slot" and returns false whenever the slot has no ICCID). Every working
// AIDL HAL fills this field - even for a PIN-locked SIM, because EF_ICCID
// (0x2FE2, under the MF) is readable before PIN verification.
//
// port-22.2/aosp/device_google_cuttlefish-0002-serve-iccid-of-a-pin-locked.patch
// teaches the shim to read EF_ICCID through the vendor's own SIM_IO
// (RIL_REQUEST_SIM_IO, the same request the framework uses for every EF
// read), cache it and serve it with the next card status, after kicking the
// framework with RIL_UNSOL_RESPONSE_SIM_STATUS_CHANGED so it re-queries.
//
// This test builds that logic verbatim against minimal stand-ins for the
// RIL types (the real ones live in device/google/cuttlefish
// guest/hals/ril/reference-libril/ril.h, android-15.0.0_r32, the revision
// lineage-22.2 pins; Apache 2.0). It asserts:
//
//   1. the BCD-hex SIM_IO reply decodes to the decimal ICCID digits (low
//      nibble first, 0xF pads the end), for 19- and 20-digit ICCIDs;
//   2. malformed replies (odd length, short, non-hex, nibble > 9, fewer
//      than 10 digits) are rejected;
//   3. a successful read caches the ICCID and is served afterwards
//      (physicalSlotId and iccid filled into the v1_2 layer of the
//      converted card status);
//   4. the SIM status change kick is sent once after a successful read;
//   5. a failed read (RIL error, or sw1 != 0x90) does not cache anything
//      and does not kick;
//   6. the read is retried on later card statuses, but at most
//      AXON7_ICCID_MAX_ATTEMPTS times; a card that reports absent resets
//      the counter and drops a cached ICCID.
//
// Build and run (needs only a C++ compiler):
//   g++ -std=c++17 -O2 -Wall -Wextra -Werror -pthread -o /tmp/test-iccid
//       lineageos-22.2/tests/test-cuttlefish-iccid.cpp && /tmp/test-iccid

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <time.h>

// ---- stand-ins for the RIL types (from cuttlefish's ril.h) ----
#define RIL_CARD_MAX_APPS 8

typedef enum {
    RIL_E_SUCCESS = 0,
    RIL_E_RADIO_NOT_AVAILABLE = 1,
    RIL_E_GENERIC_FAILURE = 2
} RIL_Errno;

typedef enum {
    RIL_APPSTATE_UNKNOWN = 0
} RIL_AppState;

typedef enum {
    RIL_CARDSTATE_ABSENT = 0,
    RIL_CARDSTATE_PRESENT = 1,
    RIL_CARDSTATE_ERROR = 2,
    RIL_CARDSTATE_RESTRICTED = 3
} RIL_CardState;

typedef struct {
    RIL_AppState app_type;
    int app_state;
    int perso_substate;
    char *aid_ptr;
    char *app_label_ptr;
    int pin1_replaced;
    int pin1;
    int pin2;
} RIL_AppStatus;

typedef struct {
    RIL_CardState card_state;
    int universal_pin_state;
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
    int command;
    int fileid;
    char *path;
    int p1;
    int p2;
    int p3;
    char *data;
    char *pin2;
    char *aidPtr;
} RIL_SIM_IO_v6;

typedef struct {
    int sw1;
    int sw2;
    char *simResponse;
} RIL_SIM_IO_Response;

#define RIL_REQUEST_SIM_IO 28
#define RIL_UNSOL_RESPONSE_SIM_STATUS_CHANGED 1019
#define SIM_COUNT 1

typedef struct RequestInfo {
    int32_t token;
    struct CommandInfo *pCI;
    char local;
} RequestInfo;

typedef struct CommandInfo {
    int requestNumber;
    int (*responseFunction)(int slotId, int responseType, int token,
            RIL_Errno e, void *response, size_t responselen);
} CommandInfo;

namespace android {
inline RequestInfo *addRequestToList(int serial, int /*slotId*/, int /*request*/) {
    static RequestInfo ri = {};
    ri.token = serial;
    return &ri;
}
}  // namespace android

#define RLOGD(...) do { if (getenv("TEST_VERBOSE")) printf(__VA_ARGS__); } while (0)

// ---- test doubles around the vendor RIL ------------------------------------
static int g_vendorRequests = 0;          // CALL_ONREQUEST seen
static RIL_SIM_IO_v6 g_lastSimIo = {};
static int g_unsolSimStatusChanged = 0;   // kick seen

// The vendor copies the request data before onRequest returns (the RIL
// contract); the test double keeps its own copy of the strings, too.
static void CALL_ONREQUEST(int /*request*/, void *data, size_t /*len*/,
        RequestInfo *pRI, int /*slotId*/) {
    g_vendorRequests++;
    RIL_SIM_IO_v6 *io = (RIL_SIM_IO_v6 *)data;
    free(g_lastSimIo.path);
    g_lastSimIo = *io;
    g_lastSimIo.path = io->path ? strdup(io->path) : NULL;
    pRI->pCI->responseFunction(0, 0, pRI->token, RIL_E_SUCCESS, NULL, 0);
}

void RIL_onUnsolicitedResponse(int unsolResponse, const void *, size_t) {
    if (unsolResponse == RIL_UNSOL_RESPONSE_SIM_STATUS_CHANGED) {
        g_unsolSimStatusChanged++;
    }
}

// ---- the patch logic, copied verbatim from
// port-22.2/aosp/device_google_cuttlefish-0002 (ril_service.cpp) ----
#include <pthread.h>

#define AXON7_ICCID_MAX_ATTEMPTS 6

static pthread_mutex_t s_axon7IccidLock = PTHREAD_MUTEX_INITIALIZER;
static char s_axon7Iccid[SIM_COUNT][32];   // decimal digits, never logged
static bool s_axon7IccidValid[SIM_COUNT];
static bool s_axon7IccidInFlight[SIM_COUNT];
static int s_axon7IccidAttempts[SIM_COUNT];
static volatile int s_axon7IccidKickPending[SIM_COUNT];

static int axon7_hexVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static char *axon7_iccidFromBcdHex(const char *hex) {
    if (hex == NULL) return NULL;
    size_t n = strlen(hex);
    if (n < 20 || (n % 2) != 0) return NULL;
    char *out = (char *)calloc(n + 1, 1);
    if (out == NULL) return NULL;
    size_t o = 0;
    bool pad = false;
    for (size_t i = 0; i + 1 < n && !pad; i += 2) {
        int hi = axon7_hexVal(hex[i]);
        int lo = axon7_hexVal(hex[i + 1]);
        if (hi < 0 || lo < 0) {
            free(out);
            return NULL;
        }
        int b = (hi << 4) | lo;
        int nibbles[2] = { b & 0xF, (b >> 4) & 0xF };
        for (int j = 0; j < 2 && !pad; j++) {
            if (nibbles[j] == 0xF) {
                pad = true;
            } else if (nibbles[j] > 9) {
                free(out);
                return NULL;
            } else {
                out[o++] = (char)('0' + nibbles[j]);
            }
        }
    }
    out[o] = 0;
    if (o < 10) {
        free(out);
        return NULL;
    }
    return out;
}

static void *axon7_simStatusKickThread(void *arg) {
    int slotId = (int)(intptr_t)arg;
    struct timespec delay = { 0, 200 * 1000 * 1000 };  // 200 ms
    nanosleep(&delay, NULL);
    RIL_onUnsolicitedResponse(RIL_UNSOL_RESPONSE_SIM_STATUS_CHANGED, NULL, 0);
    s_axon7IccidKickPending[slotId] = 0;
    return NULL;
}

static void axon7_kickSimStatus(int slotId) {
    if (s_axon7IccidKickPending[slotId]) return;
    pthread_t t;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    s_axon7IccidKickPending[slotId] = 1;
    if (pthread_create(&t, &attr, axon7_simStatusKickThread,
            (void *)(intptr_t)slotId) != 0) {
        s_axon7IccidKickPending[slotId] = 0;
    }
    pthread_attr_destroy(&attr);
}

static int axon7_iccidIoResponse(int slotId, int responseType, int serial,
        RIL_Errno e, void *response, size_t responselen);

static CommandInfo s_axon7IccidIoCommand = {
        RIL_REQUEST_SIM_IO, axon7_iccidIoResponse };

static int axon7_iccidIoResponse(int slotId, int responseType, int serial,
        RIL_Errno e, void *response, size_t responselen) {
    (void)responseType;
    (void)serial;
    int sw1 = -1, sw2 = -1;
    char *iccid = NULL;
    if (e == RIL_E_SUCCESS && response != NULL
            && responselen >= sizeof(RIL_SIM_IO_Response)) {
        RIL_SIM_IO_Response *io = (RIL_SIM_IO_Response *)response;
        sw1 = io->sw1;
        sw2 = io->sw2;
        if (io->sw1 == 0x90 && io->simResponse != NULL) {
            iccid = axon7_iccidFromBcdHex(io->simResponse);
        }
    }
    pthread_mutex_lock(&s_axon7IccidLock);
    s_axon7IccidInFlight[slotId] = false;
    if (iccid != NULL) {
        snprintf(s_axon7Iccid[slotId], sizeof(s_axon7Iccid[0]), "%s", iccid);
        s_axon7IccidValid[slotId] = true;
    }
    pthread_mutex_unlock(&s_axon7IccidLock);
    if (iccid != NULL) {
        free(iccid);
        RLOGD("axon7: cached EF_ICCID (%d digits) for slot %d",
                (int)strlen(s_axon7Iccid[slotId]), slotId);
        axon7_kickSimStatus(slotId);
    } else {
        RLOGD("axon7: EF_ICCID read failed on slot %d (err %d, sw1 %d, sw2 %d)",
                slotId, (int)e, sw1, sw2);
    }
    return 0;
}

static void axon7_requestIccidIfMissing(int slotId) {
    pthread_mutex_lock(&s_axon7IccidLock);
    if (s_axon7IccidValid[slotId] || s_axon7IccidInFlight[slotId]
            || s_axon7IccidAttempts[slotId] >= AXON7_ICCID_MAX_ATTEMPTS) {
        pthread_mutex_unlock(&s_axon7IccidLock);
        return;
    }
    s_axon7IccidInFlight[slotId] = true;
    s_axon7IccidAttempts[slotId]++;
    pthread_mutex_unlock(&s_axon7IccidLock);

    RIL_SIM_IO_v6 simIo = {};
    simIo.command = 176;             // READ BINARY (TS 27.007 +CRSM)
    simIo.fileid = 0x2FE2;           // EF_ICCID
    simIo.path = strdup("3F00");     // under the MF, readable before PIN
    simIo.p1 = 0;
    simIo.p2 = 0;
    simIo.p3 = 10;                   // EF_ICCID is 10 bytes
    simIo.data = NULL;
    simIo.pin2 = NULL;
    simIo.aidPtr = NULL;
    if (simIo.path == NULL) {
        pthread_mutex_lock(&s_axon7IccidLock);
        s_axon7IccidInFlight[slotId] = false;
        pthread_mutex_unlock(&s_axon7IccidLock);
        return;
    }
    RequestInfo *pRI = android::addRequestToList(0x2FE2 /* own token */,
            slotId, RIL_REQUEST_SIM_IO);
    if (pRI == NULL) {
        free(simIo.path);
        pthread_mutex_lock(&s_axon7IccidLock);
        s_axon7IccidInFlight[slotId] = false;
        pthread_mutex_unlock(&s_axon7IccidLock);
        return;
    }
    pRI->pCI = &s_axon7IccidIoCommand;
    CALL_ONREQUEST(RIL_REQUEST_SIM_IO, &simIo, sizeof(simIo), pRI, slotId);
    free(simIo.path);
}

static void axon7_forgetCachedIccid(int slotId) {
    pthread_mutex_lock(&s_axon7IccidLock);
    if (s_axon7IccidValid[slotId]) {
        RLOGD("axon7: card no longer present, dropping the cached ICCID of slot %d",
                slotId);
    }
    s_axon7Iccid[slotId][0] = 0;
    s_axon7IccidValid[slotId] = false;
    s_axon7IccidAttempts[slotId] = 0;
    pthread_mutex_unlock(&s_axon7IccidLock);
}

static bool axon7_takeCachedIccid(int slotId, char *out, size_t outSize) {
    bool have = false;
    pthread_mutex_lock(&s_axon7IccidLock);
    if (s_axon7IccidValid[slotId] && s_axon7Iccid[slotId][0] != 0) {
        snprintf(out, outSize, "%s", s_axon7Iccid[slotId]);
        have = true;
    }
    pthread_mutex_unlock(&s_axon7IccidLock);
    return have;
}
// ---- end of the copied patch logic ----

// The v6-conversion fill from getIccCardStatusResponse is inlined in the
// test below, exactly as in the patch: the ICCID buffer and the converted
// card status are locals of the same scope, so the pointer stays valid
// while the status is served.

static int g_failures = 0;

#define CHECK(cond) do { \
    if (!(cond)) { \
        printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        g_failures++; \
    } \
} while (0)

static void waitForKick(int expect) {
    for (int i = 0; i < 40 && g_unsolSimStatusChanged < expect; i++) {
        struct timespec d = { 0, 50 * 1000 * 1000 };
        nanosleep(&d, NULL);
    }
}

int main() {
    // 1. BCD decoding: 19-digit ICCID with 0xF padding. ICCID
    //    8942012345678901234 -> digit pairs 89 42 01 23 45 67 89 01 23 4F;
    //    each byte carries the first digit of its pair in the low nibble,
    //    so the bytes are 98 24 10 32 54 76 98 10 32 f4 (the odd digit
    //    count pads the high nibble of the last byte).
    char *iccid = axon7_iccidFromBcdHex("982410325476981032f4");
    CHECK(iccid != NULL);
    CHECK(iccid && strcmp(iccid, "8942012345678901234") == 0);
    free(iccid);

    // 20-digit ICCID, no padding: 89420123456789012345 -> bytes
    // 98 24 10 32 54 76 98 10 32 54.
    iccid = axon7_iccidFromBcdHex("98241032547698103254");
    CHECK(iccid != NULL);
    CHECK(iccid && strcmp(iccid, "89420123456789012345") == 0);
    free(iccid);

    // 2. Malformed replies are rejected.
    CHECK(axon7_iccidFromBcdHex(NULL) == NULL);
    CHECK(axon7_iccidFromBcdHex("") == NULL);
    CHECK(axon7_iccidFromBcdHex("9824") == NULL);                    // short
    CHECK(axon7_iccidFromBcdHex("9824103254769810324") == NULL);     // odd length
    CHECK(axon7_iccidFromBcdHex("982410325476981032gg") == NULL);   // not hex
    CHECK(axon7_iccidFromBcdHex("9824103254769810329a") == NULL);   // nibble > 9
    CHECK(axon7_iccidFromBcdHex("ff241032547698103254") == NULL);    // F pad first
    // only 8 digits decodable -> too short
    CHECK(axon7_iccidFromBcdHex("98241032ffffffffffff") == NULL);

    // 3./4./5. The read cycle through the vendor stub.
    // No cache yet: the v6 fill leaves iccid NULL (the pre-fix state).
    RIL_CardStatus_v6 v6 = {};
    v6.card_state = RIL_CARDSTATE_PRESENT;
    v6.num_applications = 0;
    char axon7Iccid[32];  // the buffer of the conversion scope
    RIL_CardStatus_v1_2 legacy = {};
    legacy.base = v6;
    legacy.physicalSlotId = (uint32_t)0;
    if (axon7_takeCachedIccid(0, axon7Iccid, sizeof(axon7Iccid))) {
        legacy.iccid = axon7Iccid;
    }
    CHECK(legacy.iccid == NULL);
    CHECK(legacy.physicalSlotId == 0);

    // A card status while the card is present triggers the EF_ICCID read.
    int before = g_vendorRequests;
    axon7_requestIccidIfMissing(0);
    CHECK(g_vendorRequests == before + 1);
    CHECK(g_lastSimIo.command == 176);
    CHECK(g_lastSimIo.fileid == 0x2FE2);
    CHECK(g_lastSimIo.path && strcmp(g_lastSimIo.path, "3F00") == 0);
    CHECK(g_lastSimIo.p3 == 10);
    CHECK(g_lastSimIo.aidPtr == NULL);
    CHECK(g_lastSimIo.data == NULL);

    // The stub CALL_ONREQUEST completes with an error: nothing cached.
    // (Simulate by feeding the response handler directly.)
    CHECK(!axon7_takeCachedIccid(0, (char[32]){0}, 32));
    CHECK(g_unsolSimStatusChanged == 0);

    // A failing read: RIL error -> no cache, no kick.
    axon7_iccidIoResponse(0, 0, 1, RIL_E_RADIO_NOT_AVAILABLE, NULL, 0);
    CHECK(!s_axon7IccidValid[0]);
    CHECK(g_unsolSimStatusChanged == 0);

    // A failing read: sw1 != 0x90 -> no cache, no kick.
    RIL_SIM_IO_Response bad = { 0x6F, 0x00, (char *)"982410325476981032f4" };
    axon7_iccidIoResponse(0, 0, 1, RIL_E_SUCCESS, &bad, sizeof(bad));
    CHECK(!s_axon7IccidValid[0]);
    CHECK(g_unsolSimStatusChanged == 0);

    // A successful read: cache filled, kick sent once.
    RIL_SIM_IO_Response good = { 0x90, 0x00, (char *)"982410325476981032f4" };
    axon7_iccidIoResponse(0, 0, 1, RIL_E_SUCCESS, &good, sizeof(good));
    CHECK(s_axon7IccidValid[0]);
    waitForKick(1);
    CHECK(g_unsolSimStatusChanged == 1);

    // The next card status carries the ICCID and the slot id.
    RIL_CardStatus_v1_2 legacy2 = {};
    legacy2.base = v6;
    legacy2.physicalSlotId = (uint32_t)0;
    if (axon7_takeCachedIccid(0, axon7Iccid, sizeof(axon7Iccid))) {
        legacy2.iccid = axon7Iccid;
    }
    CHECK(legacy2.iccid != NULL);
    CHECK(strcmp(legacy2.iccid, "8942012345678901234") == 0);
    CHECK(legacy2.physicalSlotId == 0);

    // With the cache filled no further reads are issued.
    before = g_vendorRequests;
    axon7_requestIccidIfMissing(0);
    CHECK(g_vendorRequests == before);

    // 6. The attempt cap: with a permanently failing read, at most
    // AXON7_ICCID_MAX_ATTEMPTS reads; an absent card resets the counter
    // and drops the cache.
    axon7_forgetCachedIccid(0);
    CHECK(legacy2.iccid != NULL);  // the caller's copy, of course, untouched
    CHECK(!axon7_takeCachedIccid(0, (char[32]){0}, 32));
    for (int i = 0; i < AXON7_ICCID_MAX_ATTEMPTS; i++) {
        axon7_requestIccidIfMissing(0);
        axon7_iccidIoResponse(0, 0, 1, RIL_E_GENERIC_FAILURE, NULL, 0);
    }
    int total = g_vendorRequests;
    axon7_requestIccidIfMissing(0);
    CHECK(g_vendorRequests == total);  // capped

    // Card absent resets: the next present card can read again.
    v6.card_state = RIL_CARDSTATE_ABSENT;
    axon7_forgetCachedIccid(0);
    v6.card_state = RIL_CARDSTATE_PRESENT;
    axon7_requestIccidIfMissing(0);
    CHECK(g_vendorRequests == total + 1);
    axon7_iccidIoResponse(0, 0, 1, RIL_E_SUCCESS, &good, sizeof(good));
    CHECK(s_axon7IccidValid[0]);
    waitForKick(2);
    CHECK(g_unsolSimStatusChanged == 2);

    if (g_failures == 0) {
        printf("test-cuttlefish-iccid: all checks passed\n");
        return 0;
    }
    printf("test-cuttlefish-iccid: %d check(s) FAILED\n", g_failures);
    return 1;
}
