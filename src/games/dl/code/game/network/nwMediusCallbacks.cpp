#include "common.h"
#include "game_section.h"
#include "types.h"
#include "nw.h"

struct MediusAccountGetIDResponse;
struct MediusAccountLoginResponse;
struct MediusAccountRegistrationResponse;
struct MediusAddToBuddyListResponse;
struct MediusAddToIgnoreListResponse;
struct MediusBinaryFwdMessage;
struct MediusChannelInfoResponse;
struct MediusChannelList_ExtraInfoResponse;
struct MediusCheckMyClanInvitationsResponse;
struct MediusClanLadderListResponse;
struct MediusClanLadderPositionResponse;
struct MediusClearGameListFilterResponse;
struct MediusCreateChannelResponse;
struct MediusCreateClanResponse;
struct MediusDeleteClanMessageResponse;
struct MediusDisbandClanResponse;
struct MediusErrorMessage;
struct MediusFileCloseResponse;
struct MediusFileCreateResponse;
struct MediusFileDeleteResponse;
struct MediusFileDownloadResponse;
struct MediusFileListResponse;
struct MediusFileUploadResponse;
struct MediusFindPlayerResponse;
struct MediusGameList_ExtraInfoResponse;
struct MediusGameWorldPlayerListResponse;
struct MediusGenericChatFwdMessage;
struct MediusGenericChatSetFilterResponse;
struct MediusGetAllClanMessagesResponse;
struct MediusGetAnnouncementsResponse;
struct MediusGetBuddyList_ExtraInfoResponse;
struct MediusGetClanByIDResponse;
struct MediusGetClanByNameResponse;
struct MediusGetClanInvitationsSentResponse;
struct MediusGetClanMemberList_ExtraInfoResponse;
struct MediusGetClanTeamChallengeHistoryResponse;
struct MediusGetClanTeamChallengesResponse;
struct MediusGetIgnoreListResponse;
struct MediusGetLobbyPlayerNames_ExtraInfoResponse;
struct MediusGetLocationsResponse;
struct MediusGetMyClanMessagesResponse;
struct MediusGetMyClansResponse;
struct MediusGetPolicyResponse;
struct MediusGetServerTimeResponse;
struct MediusGetTotalRankingsResponse;
struct MediusInvitePlayerToClanResponse;
struct MediusJoinChannelResponse;
struct MediusJoinGameResponse;
struct MediusLadderList_ExtraInfoResponse;
struct MediusLadderPosition_ExtraInfoResponse;
struct MediusModifyClanMessageResponse;
struct MediusPlayerInfoResponse;
struct MediusRemoveFromBuddyListResponse;
struct MediusRemoveFromIgnoreListResponse;
struct MediusRemovePlayerFromClanResponse;
struct MediusRequestClanTeamChallengeResponse;
struct MediusRespondToClanInvitationResponse;
struct MediusRespondToClanTeamChallengeResponse;
struct MediusRevokeClanInvitationResponse;
struct MediusRevokeClanTeamChallengeResponse;
struct MediusSendClanMessageResponse;
struct MediusSessionBeginResponse;
struct MediusSessionEndResponse;
struct MediusSetGameListFilterResponse;
struct MediusSetLobbyWorldFilterResponse;
struct MediusStatusResponse;
struct MediusTextFilterResponse;
struct MediusTransferClanLeadershipResponse;
struct MediusUniverseNewsResponse;
struct MediusUniverseVariableInformationResponse;

extern s32 nwMGCL_Get_MediusWorldID(void) __asm__("nwMGCL_Get_MediusWorldID");
extern void nwMGCL_Set_MediusWorldID(s32) __asm__("nwMGCL_Set_MediusWorldID");

void nwAccountCreateCallback(MediusAccountRegistrationResponse *p_response, void *arg) __asm__("nwAccountCreateCallback");
GAME_SECTION(nwAccountCreateCallback) void nwAccountCreateCallback(MediusAccountRegistrationResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_AccountCreateCallback != 0) {
        g_nwCallbacks.m_AccountCreateCallback(p_response, arg);
    }
}

void nwAccountDeleteCallback(MediusStatusResponse *p_response, void *arg) __asm__("nwAccountDeleteCallback");
GAME_SECTION(nwAccountDeleteCallback) void nwAccountDeleteCallback(MediusStatusResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_AccountDeleteCallback != 0) {
        g_nwCallbacks.m_AccountDeleteCallback(p_response, arg);
    }
}

void nwAccountGetIDCallback(MediusAccountGetIDResponse *p_response, void *arg) __asm__("nwAccountGetIDCallback");
GAME_SECTION(nwAccountGetIDCallback) void nwAccountGetIDCallback(MediusAccountGetIDResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_AccountGetIDCallback != 0) {
        g_nwCallbacks.m_AccountGetIDCallback(p_response, arg);
    }
}

void nwAccountLoginCallback(MediusAccountLoginResponse *p_response, void *arg) __asm__("nwAccountLoginCallback");
GAME_SECTION(nwAccountLoginCallback) void nwAccountLoginCallback(MediusAccountLoginResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_AccountLoginCallback != 0) {
        g_nwCallbacks.m_AccountLoginCallback(p_response, arg);
    }
}

void nwAccountLogoutCallback(MediusStatusResponse *p_response, void *arg) __asm__("nwAccountLogoutCallback");
GAME_SECTION(nwAccountLogoutCallback) void nwAccountLogoutCallback(MediusStatusResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_AccountLogoutCallback != 0) {
        g_nwCallbacks.m_AccountLogoutCallback(p_response, arg);
    }
}

void nwBuddyAddBuddyCallback(MediusAddToBuddyListResponse *p_response, void *arg) __asm__("nwBuddyAddBuddyCallback");
GAME_SECTION(nwBuddyAddBuddyCallback) void nwBuddyAddBuddyCallback(MediusAddToBuddyListResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_BuddyAddBuddyCallback != 0) {
        g_nwCallbacks.m_BuddyAddBuddyCallback(p_response, arg);
    }
}

void nwBuddyGetBuddyListCallback(MediusGetBuddyList_ExtraInfoResponse *p_response, void *arg) __asm__("nwBuddyGetBuddyListCallback");
GAME_SECTION(nwBuddyGetBuddyListCallback) void nwBuddyGetBuddyListCallback(MediusGetBuddyList_ExtraInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_BuddyGetBuddyListCallback != 0) {
        g_nwCallbacks.m_BuddyGetBuddyListCallback(p_response, arg);
    }
}

void nwBuddyRemoveBuddyCallback(MediusRemoveFromBuddyListResponse *p_response, void *arg) __asm__("nwBuddyRemoveBuddyCallback");
GAME_SECTION(nwBuddyRemoveBuddyCallback) void nwBuddyRemoveBuddyCallback(MediusRemoveFromBuddyListResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_BuddyRemoveBuddyCallback != 0) {
        g_nwCallbacks.m_BuddyRemoveBuddyCallback(p_response, arg);
    }
}

void nwClanByNameCallback(MediusGetClanByNameResponse *p_response, void *arg) __asm__("nwClanByNameCallback");
GAME_SECTION(nwClanByNameCallback) void nwClanByNameCallback(MediusGetClanByNameResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanByNameCallback != 0) {
        g_nwCallbacks.m_ClanByNameCallback(p_response, arg);
    }
}

void nwClanByIDCallback(MediusGetClanByIDResponse *p_response, void *arg) __asm__("nwClanByIDCallback");
GAME_SECTION(nwClanByIDCallback) void nwClanByIDCallback(MediusGetClanByIDResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanByIDCallback != 0) {
        g_nwCallbacks.m_ClanByIDCallback(p_response, arg);
    }
}

void nwClanCreateClanCallback(MediusCreateClanResponse *p_response, void *arg) __asm__("nwClanCreateClanCallback");
GAME_SECTION(nwClanCreateClanCallback) void nwClanCreateClanCallback(MediusCreateClanResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanCreateClanCallback != 0) {
        g_nwCallbacks.m_ClanCreateClanCallback(p_response, arg);
    }
}

void nwClanDisbandClanCallback(MediusDisbandClanResponse *p_response, void *arg) __asm__("nwClanDisbandClanCallback");
GAME_SECTION(nwClanDisbandClanCallback) void nwClanDisbandClanCallback(MediusDisbandClanResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanDisbandClanCallback != 0) {
        g_nwCallbacks.m_ClanDisbandClanCallback(p_response, arg);
    }
}

void nwClanTransferClanLeadershipCallback(MediusTransferClanLeadershipResponse *p_response, void *arg) __asm__("nwClanTransferClanLeadershipCallback");
GAME_SECTION(nwClanTransferClanLeadershipCallback) void nwClanTransferClanLeadershipCallback(MediusTransferClanLeadershipResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanTransferClanLeadershipCallback != 0) {
        g_nwCallbacks.m_ClanTransferClanLeadershipCallback(p_response, arg);
    }
}

void nwClanUpdateClanTagCallback(MediusStatusResponse *p_response, void *arg) __asm__("nwClanUpdateClanTagCallback");
GAME_SECTION(nwClanUpdateClanTagCallback) void nwClanUpdateClanTagCallback(MediusStatusResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanUpdateClanTagCallback != 0) {
        g_nwCallbacks.m_ClanUpdateClanTagCallback(p_response, arg);
    }
}

void nwClanGetAllMessagesCallback(MediusGetAllClanMessagesResponse *p_response, void *arg) __asm__("nwClanGetAllMessagesCallback");
GAME_SECTION(nwClanGetAllMessagesCallback) void nwClanGetAllMessagesCallback(MediusGetAllClanMessagesResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanGetAllMessagesCallback != 0) {
        g_nwCallbacks.m_ClanGetAllMessagesCallback(p_response, arg);
    }
}

void nwClanGetClanInfoCallback(MediusGetMyClansResponse *p_response, void *arg) __asm__("nwClanGetClanInfoCallback");
GAME_SECTION(nwClanGetClanInfoCallback) void nwClanGetClanInfoCallback(MediusGetMyClansResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanGetClanInfoCallback != 0) {
        g_nwCallbacks.m_ClanGetClanInfoCallback(p_response, arg);
    }
}

void nwClanGetChallengeListCallback(MediusGetClanTeamChallengesResponse *p_response, void *arg) __asm__("nwClanGetChallengeListCallback");
GAME_SECTION(nwClanGetChallengeListCallback) void nwClanGetChallengeListCallback(MediusGetClanTeamChallengesResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanGetChallengeListCallback != 0) {
        g_nwCallbacks.m_ClanGetChallengeListCallback(p_response, arg);
    }
}

void nwClanGetChallengeHistoryListCallback(MediusGetClanTeamChallengeHistoryResponse *p_response, void *arg) __asm__("nwClanGetChallengeHistoryListCallback");
GAME_SECTION(nwClanGetChallengeHistoryListCallback) void nwClanGetChallengeHistoryListCallback(MediusGetClanTeamChallengeHistoryResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanGetChallengeHistoryListCallback != 0) {
        g_nwCallbacks.m_ClanGetChallengeHistoryListCallback(p_response, arg);
    }
}

void nwClanGetInvitesCallback(MediusCheckMyClanInvitationsResponse *p_response, void *arg) __asm__("nwClanGetInvitesCallback");
GAME_SECTION(nwClanGetInvitesCallback) void nwClanGetInvitesCallback(MediusCheckMyClanInvitationsResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanGetInvitesCallback != 0) {
        g_nwCallbacks.m_ClanGetInvitesCallback(p_response, arg);
    }
}

void nwClanGetMembersCallback(MediusGetClanMemberList_ExtraInfoResponse *p_response, void *arg) __asm__("nwClanGetMembersCallback");
GAME_SECTION(nwClanGetMembersCallback) void nwClanGetMembersCallback(MediusGetClanMemberList_ExtraInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanGetMembersCallback != 0) {
        g_nwCallbacks.m_ClanGetMembersCallback(p_response, arg);
    }
}

void nwClanGetMyMessagesCallback(MediusGetMyClanMessagesResponse *p_response, void *arg) __asm__("nwClanGetMyMessagesCallback");
GAME_SECTION(nwClanGetMyMessagesCallback) void nwClanGetMyMessagesCallback(MediusGetMyClanMessagesResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanGetMyMessagesCallback != 0) {
        g_nwCallbacks.m_ClanGetMyMessagesCallback(p_response, arg);
    }
}

void nwClanGetSentInvitesCallback(MediusGetClanInvitationsSentResponse *p_response, void *arg) __asm__("nwClanGetSentInvitesCallback");
GAME_SECTION(nwClanGetSentInvitesCallback) void nwClanGetSentInvitesCallback(MediusGetClanInvitationsSentResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanGetSentInvitesCallback != 0) {
        g_nwCallbacks.m_ClanGetSentInvitesCallback(p_response, arg);
    }
}

void nwClanGetLadderListCallback(MediusClanLadderListResponse *p_response, void *arg) __asm__("nwClanGetLadderListCallback");
GAME_SECTION(nwClanGetLadderListCallback) void nwClanGetLadderListCallback(MediusClanLadderListResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanGetLadderListCallback != 0) {
        g_nwCallbacks.m_ClanGetLadderListCallback(p_response, arg);
    }
}

void nwClanInvitePlayerCallback(MediusInvitePlayerToClanResponse *p_response, void *arg) __asm__("nwClanInvitePlayerCallback");
GAME_SECTION(nwClanInvitePlayerCallback) void nwClanInvitePlayerCallback(MediusInvitePlayerToClanResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanInvitePlayerCallback != 0) {
        g_nwCallbacks.m_ClanInvitePlayerCallback(p_response, arg);
    }
}

void nwClanInviteResponseCallback(MediusRespondToClanInvitationResponse *p_response, void *arg) __asm__("nwClanInviteResponseCallback");
GAME_SECTION(nwClanInviteResponseCallback) void nwClanInviteResponseCallback(MediusRespondToClanInvitationResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanInviteResponseCallback != 0) {
        g_nwCallbacks.m_ClanInviteResponseCallback(p_response, arg);
    }
}

void nwClanInviteRevokeCallback(MediusRevokeClanInvitationResponse *p_response, void *arg) __asm__("nwClanInviteRevokeCallback");
GAME_SECTION(nwClanInviteRevokeCallback) void nwClanInviteRevokeCallback(MediusRevokeClanInvitationResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanInviteRevokeCallback != 0) {
        g_nwCallbacks.m_ClanInviteRevokeCallback(p_response, arg);
    }
}

void nwClanLadderPositionCallback(MediusClanLadderPositionResponse *p_response, void *arg) __asm__("nwClanLadderPositionCallback");
GAME_SECTION(nwClanLadderPositionCallback) void nwClanLadderPositionCallback(MediusClanLadderPositionResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanLadderPositionCallback != 0) {
        g_nwCallbacks.m_ClanLadderPositionCallback(p_response, arg);
    }
}

void nwClanRemovePlayerCallback(MediusRemovePlayerFromClanResponse *p_response, void *arg) __asm__("nwClanRemovePlayerCallback");
GAME_SECTION(nwClanRemovePlayerCallback) void nwClanRemovePlayerCallback(MediusRemovePlayerFromClanResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanRemovePlayerCallback != 0) {
        g_nwCallbacks.m_ClanRemovePlayerCallback(p_response, arg);
    }
}

void nwClanSendMessageCallback(MediusSendClanMessageResponse *p_response, void *arg) __asm__("nwClanSendMessageCallback");
GAME_SECTION(nwClanSendMessageCallback) void nwClanSendMessageCallback(MediusSendClanMessageResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanSendMessageCallback != 0) {
        g_nwCallbacks.m_ClanSendMessageCallback(p_response, arg);
    }
}

void nwClanSendChallengeCallback(MediusRequestClanTeamChallengeResponse *p_response, void *arg) __asm__("nwClanSendChallengeCallback");
GAME_SECTION(nwClanSendChallengeCallback) void nwClanSendChallengeCallback(MediusRequestClanTeamChallengeResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanSendChallengeCallback != 0) {
        g_nwCallbacks.m_ClanSendChallengeCallback(p_response, arg);
    }
}

void nwClanRevokeChallengeCallback(MediusRevokeClanTeamChallengeResponse *p_response, void *arg) __asm__("nwClanRevokeChallengeCallback");
GAME_SECTION(nwClanRevokeChallengeCallback) void nwClanRevokeChallengeCallback(MediusRevokeClanTeamChallengeResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanRevokeChallengeCallback != 0) {
        g_nwCallbacks.m_ClanRevokeChallengeCallback(p_response, arg);
    }
}

void nwClanRespondToChallengeCallback(MediusRespondToClanTeamChallengeResponse *p_response, void *arg) __asm__("nwClanRespondToChallengeCallback");
GAME_SECTION(nwClanRespondToChallengeCallback) void nwClanRespondToChallengeCallback(MediusRespondToClanTeamChallengeResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanRespondToChallengeCallback != 0) {
        g_nwCallbacks.m_ClanRespondToChallengeCallback(p_response, arg);
    }
}

void nwClanModifyMessageCallback(MediusModifyClanMessageResponse *p_response, void *arg) __asm__("nwClanModifyMessageCallback");
GAME_SECTION(nwClanModifyMessageCallback) void nwClanModifyMessageCallback(MediusModifyClanMessageResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanModifyMessageCallback != 0) {
        g_nwCallbacks.m_ClanModifyMessageCallback(p_response, arg);
    }
}

void nwClanDeleteMessageCallback(MediusDeleteClanMessageResponse *p_response, void *arg) __asm__("nwClanDeleteMessageCallback");
GAME_SECTION(nwClanDeleteMessageCallback) void nwClanDeleteMessageCallback(MediusDeleteClanMessageResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_ClanDeleteMessageCallback != 0) {
        g_nwCallbacks.m_ClanDeleteMessageCallback(p_response, arg);
    }
}

void nwGameAcquireGameInfoCallback(MediusGameInfoResponse *p_response, void *arg) __asm__("nwGameAcquireGameInfoCallback");
GAME_SECTION(nwGameAcquireGameInfoCallback) void nwGameAcquireGameInfoCallback(MediusGameInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_GameAcquireGameInfoCallback != 0) {
        g_nwCallbacks.m_GameAcquireGameInfoCallback(p_response, arg);
    }
}

void nwGameAcquireGamePlayersCallback(MediusGameWorldPlayerListResponse *p_response, void *arg) __asm__("nwGameAcquireGamePlayersCallback");
GAME_SECTION(nwGameAcquireGamePlayersCallback) void nwGameAcquireGamePlayersCallback(MediusGameWorldPlayerListResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_GameAcquireGamePlayersCallback != 0) {
        g_nwCallbacks.m_GameAcquireGamePlayersCallback(p_response, arg);
    }
}

void nwGameJoinCallback(MediusJoinGameResponse *p_response, void *arg) __asm__("nwGameJoinCallback");
GAME_SECTION(nwGameJoinCallback) void nwGameJoinCallback(MediusJoinGameResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_GameJoinCallback != 0) {
        g_nwCallbacks.m_GameJoinCallback(p_response, arg);
    }
}

void nwGameListClearFilterCallback(MediusClearGameListFilterResponse *p_response, void *arg) __asm__("nwGameListClearFilterCallback");
GAME_SECTION(nwGameListClearFilterCallback) void nwGameListClearFilterCallback(MediusClearGameListFilterResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_GameListClearFilterCallback != 0) {
        g_nwCallbacks.m_GameListClearFilterCallback(p_response, arg);
    }
}

void nwGameListGetGameListCallback(MediusGameList_ExtraInfoResponse *p_response, void *arg) __asm__("nwGameListGetGameListCallback");
GAME_SECTION(nwGameListGetGameListCallback) void nwGameListGetGameListCallback(MediusGameList_ExtraInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_GameListGetGameListCallback != 0) {
        g_nwCallbacks.m_GameListGetGameListCallback(p_response, arg);
    }
}

void nwGameListSetFilterCallback(MediusSetGameListFilterResponse *p_response, void *arg) __asm__("nwGameListSetFilterCallback");
GAME_SECTION(nwGameListSetFilterCallback) void nwGameListSetFilterCallback(MediusSetGameListFilterResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_GameListSetFilterCallback != 0) {
        g_nwCallbacks.m_GameListSetFilterCallback(p_response, arg);
    }
}

void nwSessionEndCallback(MediusSessionEndResponse *p_response, void *arg) __asm__("nwSessionEndCallback");
GAME_SECTION(nwSessionEndCallback) void nwSessionEndCallback(MediusSessionEndResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_SessionEndCallback != 0) {
        g_nwCallbacks.m_SessionEndCallback(p_response, arg);
    }
}

void nwGameRefreshGameInfoCallback(MediusGameInfoResponse *p_response, void *arg) __asm__("nwGameRefreshGameInfoCallback");
GAME_SECTION(nwGameRefreshGameInfoCallback) void nwGameRefreshGameInfoCallback(MediusGameInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_GameRefreshGameInfoCallback != 0) {
        g_nwCallbacks.m_GameRefreshGameInfoCallback(p_response, arg);
    }
}

void nwGameRefreshGamePlayersCallback(MediusGameWorldPlayerListResponse *p_response, void *arg) __asm__("nwGameRefreshGamePlayersCallback");
GAME_SECTION(nwGameRefreshGamePlayersCallback) void nwGameRefreshGamePlayersCallback(MediusGameWorldPlayerListResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_GameRefreshGamePlayersCallback != 0) {
        g_nwCallbacks.m_GameRefreshGamePlayersCallback(p_response, arg);
    }
}

void nwIgnoreListAddToIgnoreListCallback(MediusAddToIgnoreListResponse *p_response, void *arg) __asm__("nwIgnoreListAddToIgnoreListCallback");
GAME_SECTION(nwIgnoreListAddToIgnoreListCallback) void nwIgnoreListAddToIgnoreListCallback(MediusAddToIgnoreListResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_IgnoreListAddToIgnoreListCallback != 0) {
        g_nwCallbacks.m_IgnoreListAddToIgnoreListCallback(p_response, arg);
    }
}

void nwIgnoreListGetIgnoreListCallback(MediusGetIgnoreListResponse *p_response, void *arg) __asm__("nwIgnoreListGetIgnoreListCallback");
GAME_SECTION(nwIgnoreListGetIgnoreListCallback) void nwIgnoreListGetIgnoreListCallback(MediusGetIgnoreListResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_IgnoreListGetIgnoreListCallback != 0) {
        g_nwCallbacks.m_IgnoreListGetIgnoreListCallback(p_response, arg);
    }
}

void nwIgnoreListRemoveFromIgnoreListCallback(MediusRemoveFromIgnoreListResponse *p_response, void *arg) __asm__("nwIgnoreListRemoveFromIgnoreListCallback");
GAME_SECTION(nwIgnoreListRemoveFromIgnoreListCallback) void nwIgnoreListRemoveFromIgnoreListCallback(MediusRemoveFromIgnoreListResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_IgnoreListRemoveFromIgnoreListCallback != 0) {
        g_nwCallbacks.m_IgnoreListRemoveFromIgnoreListCallback(p_response, arg);
    }
}

void nwLadderGetLadderListCallback(MediusLadderList_ExtraInfoResponse *p_response, void *arg) __asm__("nwLadderGetLadderListCallback");
GAME_SECTION(nwLadderGetLadderListCallback) void nwLadderGetLadderListCallback(MediusLadderList_ExtraInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_LadderGetLadderListCallback != 0) {
        g_nwCallbacks.m_LadderGetLadderListCallback(p_response, arg);
    }
}

void nwLocationQueryLocationsCallback(MediusGetLocationsResponse *p_response, void *arg) __asm__("nwLocationQueryLocationsCallback");
GAME_SECTION(nwLocationQueryLocationsCallback) void nwLocationQueryLocationsCallback(MediusGetLocationsResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_LocationQueryLocationsCallback != 0) {
        g_nwCallbacks.m_LocationQueryLocationsCallback(p_response, arg);
    }
}

void nwPlayerGetPlayerInfoCallback(MediusPlayerInfoResponse *p_response, void *arg) __asm__("nwPlayerGetPlayerInfoCallback");
GAME_SECTION(nwPlayerGetPlayerInfoCallback) void nwPlayerGetPlayerInfoCallback(MediusPlayerInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_PlayerGetPlayerInfoCallback != 0) {
        g_nwCallbacks.m_PlayerGetPlayerInfoCallback(p_response, arg);
    }
}

void nwPlayerFindPlayerCallback(MediusFindPlayerResponse *p_response, void *arg) __asm__("nwPlayerFindPlayerCallback");
GAME_SECTION(nwPlayerFindPlayerCallback) void nwPlayerFindPlayerCallback(MediusFindPlayerResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_PlayerFindPlayerCallback != 0) {
        g_nwCallbacks.m_PlayerFindPlayerCallback(p_response, arg);
    }
}

void nwRoomClearRoomFilterCallback(MediusSetLobbyWorldFilterResponse *p_response, void *arg) __asm__("nwRoomClearRoomFilterCallback");
GAME_SECTION(nwRoomClearRoomFilterCallback) void nwRoomClearRoomFilterCallback(MediusSetLobbyWorldFilterResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_RoomClearRoomFilterCallback != 0) {
        g_nwCallbacks.m_RoomClearRoomFilterCallback(p_response, arg);
    }
}

void nwRoomCreateCallback(MediusCreateChannelResponse *p_response, void *arg) __asm__("nwRoomCreateCallback");
GAME_SECTION(nwRoomCreateCallback) void nwRoomCreateCallback(MediusCreateChannelResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_RoomCreateCallback != 0) {
        g_nwCallbacks.m_RoomCreateCallback(p_response, arg);
    }
}

void nwRoomGetInfoCallback(MediusChannelInfoResponse *p_response, void *arg) __asm__("nwRoomGetInfoCallback");
GAME_SECTION(nwRoomGetInfoCallback) void nwRoomGetInfoCallback(MediusChannelInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_RoomGetInfoCallback != 0) {
        g_nwCallbacks.m_RoomGetInfoCallback(p_response, arg);
    }
}

void nwRoomJoinCallback(MediusJoinChannelResponse *p_response, void *arg) __asm__("nwRoomJoinCallback");
GAME_SECTION(nwRoomJoinCallback) void nwRoomJoinCallback(MediusJoinChannelResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_RoomJoinCallback != 0) {
        g_nwCallbacks.m_RoomJoinCallback(p_response, arg);
    }
}

void nwRoomRefreshPlayerListCallback(MediusGetLobbyPlayerNames_ExtraInfoResponse *p_response, void *arg) __asm__("nwRoomRefreshPlayerListCallback");
GAME_SECTION(nwRoomRefreshPlayerListCallback) void nwRoomRefreshPlayerListCallback(MediusGetLobbyPlayerNames_ExtraInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_RoomRefreshPlayerListCallback != 0) {
        g_nwCallbacks.m_RoomRefreshPlayerListCallback(p_response, arg);
    }
}

void nwRoomRefreshRoomListCallback(MediusChannelList_ExtraInfoResponse *p_response, void *arg) __asm__("nwRoomRefreshRoomListCallback");
GAME_SECTION(nwRoomRefreshRoomListCallback) void nwRoomRefreshRoomListCallback(MediusChannelList_ExtraInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_RoomRefreshRoomListCallback != 0) {
        g_nwCallbacks.m_RoomRefreshRoomListCallback(p_response, arg);
    }
}

void nwRoomSetRoomFilterCallback(MediusSetLobbyWorldFilterResponse *p_response, void *arg) __asm__("nwRoomSetRoomFilterCallback");
GAME_SECTION(nwRoomSetRoomFilterCallback) void nwRoomSetRoomFilterCallback(MediusSetLobbyWorldFilterResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_RoomSetRoomFilterCallback != 0) {
        g_nwCallbacks.m_RoomSetRoomFilterCallback(p_response, arg);
    }
}

void nwSessionBeginCallback(MediusSessionBeginResponse *p_response, void *arg) __asm__("nwSessionBeginCallback");
GAME_SECTION(nwSessionBeginCallback) void nwSessionBeginCallback(MediusSessionBeginResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_SessionBeginCallback != 0) {
        g_nwCallbacks.m_SessionBeginCallback(p_response, arg);
    }
}

void nwUtilChatToggleCallback(MediusGenericChatSetFilterResponse *p_response, void *arg) __asm__("nwUtilChatToggleCallback");
GAME_SECTION(nwUtilChatToggleCallback) void nwUtilChatToggleCallback(MediusGenericChatSetFilterResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_UtilChatToggleCallback != 0) {
        g_nwCallbacks.m_UtilChatToggleCallback(p_response, arg);
    }
}

void nwSessionGetUniversesCallback(MediusUniverseVariableInformationResponse *p_response, void *arg) __asm__("nwSessionGetUniversesCallback");
GAME_SECTION(nwSessionGetUniversesCallback) void nwSessionGetUniversesCallback(MediusUniverseVariableInformationResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_SessionGetUniversesCallback != 0) {
        g_nwCallbacks.m_SessionGetUniversesCallback(p_response, arg);
    }
}

void nwSessionGetUniverseNewsCallback(MediusUniverseNewsResponse *p_response, void *arg) __asm__("nwSessionGetUniverseNewsCallback");
GAME_SECTION(nwSessionGetUniverseNewsCallback) void nwSessionGetUniverseNewsCallback(MediusUniverseNewsResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_SessionGetUniverseNewsCallback != 0) {
        g_nwCallbacks.m_SessionGetUniverseNewsCallback(p_response, arg);
    }
}

void nwUtilFilterCallback(MediusTextFilterResponse *p_response, void *arg) __asm__("nwUtilFilterCallback");
GAME_SECTION(nwUtilFilterCallback) void nwUtilFilterCallback(MediusTextFilterResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_UtilFilterCallback != 0) {
        g_nwCallbacks.m_UtilFilterCallback(p_response, arg);
    }
}

void nwUtilRefreshAnnouncementListCallback(MediusGetAnnouncementsResponse *p_response, void *arg) __asm__("nwUtilRefreshAnnouncementListCallback");
GAME_SECTION(nwUtilRefreshAnnouncementListCallback) void nwUtilRefreshAnnouncementListCallback(MediusGetAnnouncementsResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_UtilRefreshAnnouncementListCallback != 0) {
        g_nwCallbacks.m_UtilRefreshAnnouncementListCallback(p_response, arg);
    }
}

void nwUtilGetPolicyCallback(MediusGetPolicyResponse *p_response, void *arg) __asm__("nwUtilGetPolicyCallback");
GAME_SECTION(nwUtilGetPolicyCallback) void nwUtilGetPolicyCallback(MediusGetPolicyResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_UtilGetPolicyCallback != 0) {
        g_nwCallbacks.m_UtilGetPolicyCallback(p_response, arg);
    }
}

void nwFileCreateCallback(MediusFileCreateResponse *p_response, void *arg) __asm__("nwFileCreateCallback");
GAME_SECTION(nwFileCreateCallback) void nwFileCreateCallback(MediusFileCreateResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_FileCreateCallback != 0) {
        g_nwCallbacks.m_FileCreateCallback(p_response, arg);
    }
}

void nwFileUploadCallback(MediusFileUploadResponse *p_response, void *arg) __asm__("nwFileUploadCallback");
GAME_SECTION(nwFileUploadCallback) void nwFileUploadCallback(MediusFileUploadResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_FileUploadCallback != 0) {
        g_nwCallbacks.m_FileUploadCallback(p_response, arg);
    }
}

void nwFileCloseCallback(MediusFileCloseResponse *p_response, void *arg) __asm__("nwFileCloseCallback");
GAME_SECTION(nwFileCloseCallback) void nwFileCloseCallback(MediusFileCloseResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_FileCloseCallback != 0) {
        g_nwCallbacks.m_FileCloseCallback(p_response, arg);
    }
}

void nwFileDownloadCallback(MediusFileDownloadResponse *p_response, void *arg) __asm__("nwFileDownloadCallback");
GAME_SECTION(nwFileDownloadCallback) void nwFileDownloadCallback(MediusFileDownloadResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_FileDownloadCallback != 0) {
        g_nwCallbacks.m_FileDownloadCallback(p_response, arg);
    }
}

void nwFileListCallback(MediusFileListResponse *p_response, void *arg) __asm__("nwFileListCallback");
GAME_SECTION(nwFileListCallback) void nwFileListCallback(MediusFileListResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_FileListCallback != 0) {
        g_nwCallbacks.m_FileListCallback(p_response, arg);
    }
}

void nwBinaryMsgCallback(MediusBinaryFwdMessage *p_response, void *arg) __asm__("nwBinaryMsgCallback");
GAME_SECTION(nwBinaryMsgCallback) void nwBinaryMsgCallback(MediusBinaryFwdMessage *p_response, void *arg) {
    if (g_nwCallbacks.m_BinaryMsgCallback != 0) {
        g_nwCallbacks.m_BinaryMsgCallback(p_response, arg);
    }
}

void nwChatCallback(MediusGenericChatFwdMessage *p_response, void *arg) __asm__("nwChatCallback");
GAME_SECTION(nwChatCallback) void nwChatCallback(MediusGenericChatFwdMessage *p_response, void *arg) {
    if (g_nwCallbacks.m_ChatCallback != 0) {
        g_nwCallbacks.m_ChatCallback(p_response, arg);
    }
}

void nwErrorMessageCallback(MediusErrorMessage *p_response, void *arg) __asm__("nwErrorMessageCallback");
GAME_SECTION(nwErrorMessageCallback) void nwErrorMessageCallback(MediusErrorMessage *p_response, void *arg) {
    if (g_nwCallbacks.m_ErrorMessageCallback != 0) {
        g_nwCallbacks.m_ErrorMessageCallback(p_response, arg);
    }
}

void nwReassignWorldIDCallback(MediusReassignGameMediusWorldID *p_response, void *arg) __asm__("nwReassignWorldIDCallback");
GAME_SECTION(nwReassignWorldIDCallback) void nwReassignWorldIDCallback(MediusReassignGameMediusWorldID *p_response, void *arg) {
    if (nwMGCL_Get_MediusWorldID() >= 0) {
        nwMGCL_Set_MediusWorldID(p_response->NewMediusWorldID);
    }
}

void nwSetLocalizationParametersCallback(MediusStatusResponse *p_response, void *arg) __asm__("FUN_0015d700");
GAME_SECTION(FUN_0015d700) void nwSetLocalizationParametersCallback(MediusStatusResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_SetLocalizationParametersCallback != 0) {
        g_nwCallbacks.m_SetLocalizationParametersCallback(p_response, arg);
    }
}

void nwLadderPositionCallback(MediusLadderPosition_ExtraInfoResponse *p_response, void *arg) __asm__("FUN_0015d728");
GAME_SECTION(FUN_0015d728) void nwLadderPositionCallback(MediusLadderPosition_ExtraInfoResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_LadderPositionCallback != 0) {
        g_nwCallbacks.m_LadderPositionCallback(p_response, arg);
    }
}

void nwFileDeleteCallback(MediusFileDeleteResponse *p_response, void *arg) __asm__("FUN_0015d750");
GAME_SECTION(FUN_0015d750) void nwFileDeleteCallback(MediusFileDeleteResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_FileDeleteCallback != 0) {
        g_nwCallbacks.m_FileDeleteCallback(p_response, arg);
    }
}

void nwGetTotalRankingsCallback(MediusGetTotalRankingsResponse *p_response, void *arg) __asm__("FUN_0015d778");
GAME_SECTION(FUN_0015d778) void nwGetTotalRankingsCallback(MediusGetTotalRankingsResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_GetTotalRankingsCallback != 0) {
        g_nwCallbacks.m_GetTotalRankingsCallback(p_response, arg);
    }
}

void nwUtilUpdateServerTimeCallback(MediusGetServerTimeResponse *p_response, void *arg) __asm__("FUN_0015d7a0");
GAME_SECTION(FUN_0015d7a0) void nwUtilUpdateServerTimeCallback(MediusGetServerTimeResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_UtilUpdateServerTimeCallback != 0) {
        g_nwCallbacks.m_UtilUpdateServerTimeCallback(p_response, arg);
    }
}

void nwUtilSetAutoChatHistoryCallback(MediusStatusResponse *p_response, void *arg) __asm__("FUN_0015d7c8");
GAME_SECTION(FUN_0015d7c8) void nwUtilSetAutoChatHistoryCallback(MediusStatusResponse *p_response, void *arg) {
    if (g_nwCallbacks.m_UtilSetAutoChatHistoryCallback != 0) {
        g_nwCallbacks.m_UtilSetAutoChatHistoryCallback(p_response, arg);
    }
}

void nwRetailExtraCallback168(void *p_response, void *arg) __asm__("FUN_0015d7f0");
GAME_SECTION(FUN_0015d7f0) void nwRetailExtraCallback168(void *p_response, void *arg) {
    if (g_nwCallbacks.m_RetailExtraCallback168 != 0) {
        g_nwCallbacks.m_RetailExtraCallback168(p_response, arg);
    }
}
