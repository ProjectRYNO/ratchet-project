#include "common.h"
#include "MediusRequests.h"

#define MEDIUS_BILLING_SECTION(name) __attribute__((section(".medius_billing_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_billing_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef enum { MBILL_OK = 0, MBILL_GENERAL_ERROR = -1 } mbill_Result;
typedef void (*MediusBillingLogoutCallback)(void);

// Billing request state; 3 asks the billing update to log out.
extern int mediusBillingState;
// Server library version string, filled from the server's version reply.
extern char mediusBillingServerVersion[];
// Logout completion callback and its user argument.
extern MediusBillingLogoutCallback mediusBillingLogoutCallback;
extern void *mediusBillingLogoutEcho;
// Non-zero once the billing library is loaded.
extern int mediusBillingLoaded;
extern char *strncpy(char *, const char *, unsigned int);
extern int sprintf(char *, const char *, ...);

typedef struct { int w[25]; } MediusBillingExtra;
typedef struct {
    /* 0x000 */ int LoginValue;
    /* 0x004 */ int Field4;
    /* 0x008 */ char AccountName[0x100];
    /* 0x108 */ char Password[0x40];
    /* 0x148 */ MediusBillingExtra Extra;
    char pad1AC[4];
} MediusBillingLoginParams;
typedef struct {
    /* 0x000 */ void *pUserData;
    /* 0x004 */ unsigned char Ver0;
    /* 0x005 */ unsigned char Ver1;
    /* 0x008 */ int LoginValue;
    /* 0x00C */ int Field4;
    /* 0x010 */ char AccountName[0x100];
    /* 0x110 */ char Password[0x40];
    /* 0x150 */ MediusBillingExtra Extra;
} MediusBillingLoginRequest;
extern int D_169BC0;
extern char D_169BC8[];
extern int D_169BDC;
extern void (*D_169C90)(int, unsigned int *, void *);
extern void *D_169CC0;
extern int FUN_01ed5538(void);
extern int FUN_01ed5528(void);

typedef struct {
    void *pEcho;
    int Status;
    char Major;
    char Minor;
    char pad[6];
    unsigned int LoginValue;
    short Length;
    char Text[1];
} MediusBillingLoginResponse;

void MediusBillingLogInCallback(void *a0, void *a1, void *a2, MediusBillingLoginResponse *pResp);

mbill_Result MEDIUS_BILLING_SECTION(MediusBillingClientVersion) MediusBillingClientVersion(char *pVersion, int buffSize)
{
    char version[64];

    sprintf(version, "Medius Billing Library Version %d.%d.%04d", 2, 8, 6);
    strncpy(pVersion, version, buffSize);
    pVersion[buffSize - 1] = 0;
    return MBILL_OK;
}

mbill_Result MEDIUS_BILLING_SECTION(MediusBillingServerVersion) MediusBillingServerVersion(char *pVersion, int buffSize)
{
    strncpy(pVersion, mediusBillingServerVersion, buffSize);
    pVersion[buffSize - 1] = 0;
    return MBILL_OK;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusBilling", func_01ED4430);

int MEDIUS_BILLING_SECTION(MediusBillingUpdate) MediusBillingUpdate(void)
{
    int result = -1;

    if (mediusBillingLoaded) result = 0;
    return result;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusBilling", func_01ED4450);

mbill_Result MEDIUS_BILLING_SECTION(MediusBillingIsLoaded) MediusBillingIsLoaded(void)
{
    mbill_Result result = MBILL_GENERAL_ERROR;

    if (mediusBillingLoaded) result = MBILL_OK;
    return result;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusBilling", func_01ED4478);

int MEDIUS_BILLING_SECTION(MediusBillingAccountLogin) MediusBillingAccountLogin(MediusBillingLoginParams *pParams, void *pfCallback, void *pUserData)
{
    MediusBillingLoginRequest req;
    int ver;

    if (!mediusBillingLoaded || (ver = FUN_01ed5538()) != 1) return -5;
    if (!FUN_01ed5528()) return -6;
    D_169BDC = pParams->LoginValue;
    strncpy(D_169BC8, pParams->AccountName, 0x14);
    D_169C90 = pfCallback;
    D_169CC0 = MediusBillingLogInCallback;
    D_169BC8[0x13] = 0;
    switch (D_169BC0) {
    case 1: case 2: case 3: case 4:
        {
            req.Ver0 = ver;
            req.Ver1 = ver;
            req.LoginValue = pParams->LoginValue;
            req.Field4 = pParams->Field4;
            req.pUserData = pUserData;
            strncpy(req.AccountName, pParams->AccountName, 0x100);
            req.AccountName[0xFF] = 0;
            strncpy(req.Password, pParams->Password, 0x40);
            req.Password[0x3F] = 0;
            req.Extra = pParams->Extra;
            return MediusSendMessage(1, 0xDE, sizeof(req), &req) != 0 ? -7 : 0;
        }
    default:
        return 0;
    }
}

void MEDIUS_BILLING_SECTION(MediusBillingLogInCallback) MediusBillingLogInCallback(void *a0, void *a1, void *a2, MediusBillingLoginResponse *pResp)
{
    unsigned int value;
    void *echo = pResp->pEcho;
    int status;

    sprintf(mediusBillingServerVersion, "Medius Billing Service Version %d.%d", pResp->Major, pResp->Minor);
    strncpy(D_169BC8, pResp->Text, pResp->Length);
    status = pResp->Status;
    if (status == 0) {
        value = pResp->LoginValue;
        switch (value) {
        case 2: case 3:
            mediusBillingState = 2;
            break;
        }
    } else {
        value = 0;
    }
    if (D_169C90) D_169C90(status, &value, echo);
}

mbill_Result MEDIUS_BILLING_SECTION(MediusBillingAccountLogout) MediusBillingAccountLogout(MediusBillingLogoutCallback Callback, void *cbEcho)
{
    mediusBillingLogoutCallback = Callback;
    mediusBillingLogoutEcho = cbEcho;
    mediusBillingState = 3;
    return MBILL_OK;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusBilling", func_01ED4788);

MediusErrorCode MEDIUS_BILLING_SECTION(MediusCreateClan) MediusCreateClan(MediusCreateClanRequest *MyCreateClanRequest, MediusTypeCreateClanCallback MyCreateClanCallback, void *pUserData)
{
    MyCreateClanRequest->MessageID[20] = 0;
    MyCreateClanRequest->SessionKey[16] = 0;
    MyCreateClanRequest->ClanName[31] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[72] = MyCreateClanCallback;
    gUserArguments[72] = pUserData;
    if (MediusSendMessage(1, 0x54, sizeof(MediusCreateClanRequest), MyCreateClanRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusDisbandClan) MediusDisbandClan(MediusDisbandClanRequest *MyDisbandClanRequest, MediusTypeDisbandClanCallback MyDisbandClanCallback, void *pUserData)
{
    MyDisbandClanRequest->MessageID[20] = 0;
    MyDisbandClanRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[73] = MyDisbandClanCallback;
    gUserArguments[73] = pUserData;
    if (MediusSendMessage(1, 0x56, sizeof(MediusDisbandClanRequest), MyDisbandClanRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusGetClanByName) MediusGetClanByName(MediusGetClanByNameRequest *MyGetClanByNameRequest, MediusTypeGetClanByNameCallback MyGetClanByNameCallback, void *pUserData)
{
    MyGetClanByNameRequest->MessageID[20] = 0;
    MyGetClanByNameRequest->SessionKey[16] = 0;
    MyGetClanByNameRequest->ClanName[31] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[75] = MyGetClanByNameCallback;
    gUserArguments[75] = pUserData;
    if (MediusSendMessage(1, 0x5A, sizeof(MediusGetClanByNameRequest), MyGetClanByNameRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusGetClanByID) MediusGetClanByID(MediusGetClanByIDRequest *MyGetClanByIDRequest, MediusTypeGetClanByIDCallback MyGetClanByIDCallback, void *pUserData)
{
    MyGetClanByIDRequest->MessageID[20] = 0;
    MyGetClanByIDRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[74] = MyGetClanByIDCallback;
    gUserArguments[74] = pUserData;
    if (MediusSendMessage(1, 0x58, sizeof(MediusGetClanByIDRequest), MyGetClanByIDRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusTransferClanLeadership) MediusTransferClanLeadership(MediusTransferClanLeadershipRequest *MyTransferClanLeadershipRequest, MediusTypeTransferClanLeadershipCallback MyTransferClanLeadershipCallback, void *pUserData)
{
    MyTransferClanLeadershipRequest->MessageID[20] = 0;
    MyTransferClanLeadershipRequest->SessionKey[16] = 0;
    MyTransferClanLeadershipRequest->NewLeaderAccountName[31] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[76] = MyTransferClanLeadershipCallback;
    gUserArguments[76] = pUserData;
    if (MediusSendMessage(1, 0x5C, sizeof(MediusTransferClanLeadershipRequest), MyTransferClanLeadershipRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusRemovePlayerFromClan) MediusRemovePlayerFromClan(MediusRemovePlayerFromClanRequest *MyRemovePlayerFromClanRequest, MediusTypeRemovePlayerFromClanCallback MyRemovePlayerFromClanCallback, void *pUserData)
{
    MyRemovePlayerFromClanRequest->MessageID[20] = 0;
    MyRemovePlayerFromClanRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[78] = MyRemovePlayerFromClanCallback;
    gUserArguments[78] = pUserData;
    if (MediusSendMessage(1, 0x60, sizeof(MediusRemovePlayerFromClanRequest), MyRemovePlayerFromClanRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusInvitePlayerToClan) MediusInvitePlayerToClan(MediusInvitePlayerToClanRequest *MyInvitePlayerToClanRequest, MediusTypeInvitePlayerToClanCallback MyInvitePlayerToClanCallback, void *pUserData)
{
    MyInvitePlayerToClanRequest->MessageID[20] = 0;
    MyInvitePlayerToClanRequest->SessionKey[16] = 0;
    MyInvitePlayerToClanRequest->InviteMessage[199] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[79] = MyInvitePlayerToClanCallback;
    gUserArguments[79] = pUserData;
    if (MediusSendMessage(1, 0x62, sizeof(MediusInvitePlayerToClanRequest), MyInvitePlayerToClanRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusCheckMyClanInvitations) MediusCheckMyClanInvitations(MediusCheckMyClanInvitationsRequest *MyCheckMyClanInvitationsRequest, MediusTypeCheckMyClanInvitationsCallback MyCheckMyClanInvitationsCallback, void *pUserData)
{
    MyCheckMyClanInvitationsRequest->MessageID[20] = 0;
    MyCheckMyClanInvitationsRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[80] = MyCheckMyClanInvitationsCallback;
    gUserArguments[80] = pUserData;
    if (MediusSendMessage(1, 0x64, sizeof(MediusCheckMyClanInvitationsRequest), MyCheckMyClanInvitationsRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusGetClanInvitationsSent) MediusGetClanInvitationsSent(MediusGetClanInvitationsSentRequest *MyGetClanInvitationsSentRequest, MediusTypeGetClanInvitationsSentCallback MyGetClanInvitationsSentCallback, void *pUserData)
{
    MyGetClanInvitationsSentRequest->MessageID[20] = 0;
    MyGetClanInvitationsSentRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[81] = MyGetClanInvitationsSentCallback;
    gUserArguments[81] = pUserData;
    if (MediusSendMessage(1, 0x7A, sizeof(MediusGetClanInvitationsSentRequest), MyGetClanInvitationsSentRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusRespondToClanInvitation) MediusRespondToClanInvitation(MediusRespondToClanInvitationRequest *MyRespondToClanInvitationRequest, MediusTypeRespondToClanInvitationCallback MyRespondToClanInvitationCallback, void *pUserData)
{
    MyRespondToClanInvitationRequest->MessageID[20] = 0;
    MyRespondToClanInvitationRequest->SessionKey[16] = 0;
    MyRespondToClanInvitationRequest->Message[199] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[82] = MyRespondToClanInvitationCallback;
    gUserArguments[82] = pUserData;
    if (MediusSendMessage(1, 0x66, sizeof(MediusRespondToClanInvitationRequest), MyRespondToClanInvitationRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusRevokeClanInvitation) MediusRevokeClanInvitation(MediusRevokeClanInvitationRequest *MyRevokeClanInvitationRequest, MediusTypeRevokeClanInvitationCallback MyRevokeClanInvitationCallback, void *pUserData)
{
    MyRevokeClanInvitationRequest->MessageID[20] = 0;
    MyRevokeClanInvitationRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[83] = MyRevokeClanInvitationCallback;
    gUserArguments[83] = pUserData;
    if (MediusSendMessage(1, 0x68, sizeof(MediusRevokeClanInvitationRequest), MyRevokeClanInvitationRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusGetMyClanMessages) MediusGetMyClanMessages(MediusGetMyClanMessagesRequest *MyGetMyClanMessagesRequest, MediusTypeGetMyClanMessagesCallback MyGetMyClanMessagesCallback, void *pUserData)
{
    MyGetMyClanMessagesRequest->MessageID[20] = 0;
    MyGetMyClanMessagesRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[85] = MyGetMyClanMessagesCallback;
    gUserArguments[85] = pUserData;
    if (MediusSendMessage(1, 0x6C, sizeof(MediusGetMyClanMessagesRequest), MyGetMyClanMessagesRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusSendClanMessage) MediusSendClanMessage(MediusSendClanMessageRequest *MySendClanMessageRequest, MediusTypeSendClanMessageCallback MySendClanMessageCallback, void *pUserData)
{
    MySendClanMessageRequest->MessageID[20] = 0;
    MySendClanMessageRequest->SessionKey[16] = 0;
    MySendClanMessageRequest->Message[199] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[86] = MySendClanMessageCallback;
    gUserArguments[86] = pUserData;
    if (MediusSendMessage(1, 0x6E, sizeof(MediusSendClanMessageRequest), MySendClanMessageRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusModifyClanMessage) MediusModifyClanMessage(MediusModifyClanMessageRequest *MyModifyClanMessageRequest, MediusTypeModifyClanMessageCallback MyModifyClanMessageCallback, void *pUserData)
{
    MyModifyClanMessageRequest->MessageID[20] = 0;
    MyModifyClanMessageRequest->SessionKey[16] = 0;
    MyModifyClanMessageRequest->NewMessage[199] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[87] = MyModifyClanMessageCallback;
    gUserArguments[87] = pUserData;
    if (MediusSendMessage(1, 0x70, sizeof(MediusModifyClanMessageRequest), MyModifyClanMessageRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusDeleteClanMessage) MediusDeleteClanMessage(MediusDeleteClanMessageRequest *MyDeleteClanMessageRequest, MediusTypeDeleteClanMessageCallback MyDeleteClanMessageCallback, void *pUserData)
{
    MyDeleteClanMessageRequest->MessageID[20] = 0;
    MyDeleteClanMessageRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[88] = MyDeleteClanMessageCallback;
    gUserArguments[88] = pUserData;
    if (MediusSendMessage(1, 0x72, sizeof(MediusDeleteClanMessageRequest), MyDeleteClanMessageRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusRequestClanTeamChallenge) MediusRequestClanTeamChallenge(MediusRequestClanTeamChallengeRequest *MyRequestClanTeamChallengeRequest, MediusTypeRequestClanTeamChallengeCallback MyRequestClanTeamChallengeCallback, void *pUserData)
{
    MyRequestClanTeamChallengeRequest->MessageID[20] = 0;
    MyRequestClanTeamChallengeRequest->SessionKey[16] = 0;
    MyRequestClanTeamChallengeRequest->Message[199] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[84] = MyRequestClanTeamChallengeCallback;
    gUserArguments[84] = pUserData;
    if (MediusSendMessage(1, 0x6A, sizeof(MediusRequestClanTeamChallengeRequest), MyRequestClanTeamChallengeRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusRespondToClanTeamChallenge) MediusRespondToClanTeamChallenge(MediusRespondToClanTeamChallengeRequest *MyRespondToClanTeamChallengeRequest, MediusTypeRespondToClanTeamChallengeCallback MyRespondToClanTeamChallengeCallback, void *pUserData)
{
    MyRespondToClanTeamChallengeRequest->MessageID[20] = 0;
    MyRespondToClanTeamChallengeRequest->SessionKey[16] = 0;
    MyRespondToClanTeamChallengeRequest->Message[199] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[89] = MyRespondToClanTeamChallengeCallback;
    gUserArguments[89] = pUserData;
    if (MediusSendMessage(1, 0x74, sizeof(MediusRespondToClanTeamChallengeRequest), MyRespondToClanTeamChallengeRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusRevokeClanTeamChallenge) MediusRevokeClanTeamChallenge(MediusRevokeClanTeamChallengeRequest *MyRevokeClanTeamChallengeRequest, MediusTypeRevokeClanTeamChallengeCallback MyRevokeClanTeamChallengeCallback, void *pUserData)
{
    MyRevokeClanTeamChallengeRequest->MessageID[20] = 0;
    MyRevokeClanTeamChallengeRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[90] = MyRevokeClanTeamChallengeCallback;
    gUserArguments[90] = pUserData;
    if (MediusSendMessage(1, 0x76, sizeof(MediusRevokeClanTeamChallengeRequest), MyRevokeClanTeamChallengeRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusGetClanTeamChallenges) MediusGetClanTeamChallenges(MediusGetClanTeamChallengesRequest *MyGetClanTeamChallengesRequest, MediusTypeGetClanTeamChallengesCallback MyGetClanTeamChallengesCallback, void *pUserData)
{
    MyGetClanTeamChallengesRequest->MessageID[20] = 0;
    MyGetClanTeamChallengesRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[95] = MyGetClanTeamChallengesCallback;
    gUserArguments[95] = pUserData;
    if (MediusSendMessage(1, 0x82, sizeof(MediusGetClanTeamChallengesRequest), MyGetClanTeamChallengesRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusGetMyClans) MediusGetMyClans(MediusGetMyClansRequest *MyGetMyClansRequest, MediusTypeGetMyClansCallback MyGetMyClansCallback, void *pUserData)
{
    MyGetMyClansRequest->MessageID[20] = 0;
    MyGetMyClansRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[94] = MyGetMyClansCallback;
    gUserArguments[94] = pUserData;
    if (MediusSendMessage(1, 0x7C, sizeof(MediusGetMyClansRequest), MyGetMyClansRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/MediusClientLibrary/src/MediusBilling", func_01ED5218);

MediusErrorCode MEDIUS_BILLING_SECTION(MediusGetAllClanMessages) MediusGetAllClanMessages(MediusGetAllClanMessagesRequest *MyGetAllClanMessagesRequest, MediusTypeGetAllClanMessagesCallback MyGetAllClanMessagesCallback, void *pUserData)
{
    MyGetAllClanMessagesRequest->MessageID[20] = 0;
    MyGetAllClanMessagesRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[92] = MyGetAllClanMessagesCallback;
    gUserArguments[92] = pUserData;
    if (MediusSendMessage(1, 0x7E, sizeof(MediusGetAllClanMessagesRequest), MyGetAllClanMessagesRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}

MediusErrorCode MEDIUS_BILLING_SECTION(MediusGetClanTeamChallengeHistory) MediusGetClanTeamChallengeHistory(MediusGetClanTeamChallengeHistoryRequest *MyGetClanTeamChallengeHistoryRequest, MediusTypeGetClanTeamChallengeHistoryCallback MyGetClanTeamChallengeHistoryCallback, void *pUserData)
{
    MyGetClanTeamChallengeHistoryRequest->MessageID[20] = 0;
    MyGetClanTeamChallengeHistoryRequest->SessionKey[16] = 0;
    if (GlobalInitFlag != 1) return MediusErrorNotInitialized;
    if (!(ghMyConnection != 0)) return MediusErrorNotConnected;
    gMediusFunctionPointers[93] = MyGetClanTeamChallengeHistoryCallback;
    gUserArguments[93] = pUserData;
    if (MediusSendMessage(1, 0x78, sizeof(MediusGetClanTeamChallengeHistoryRequest), MyGetClanTeamChallengeHistoryRequest) != 0) return MediusErrorSendingMessage;
    return MediusErrorNone;
}
