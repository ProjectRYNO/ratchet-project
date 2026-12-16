#include "common.h"
#include "rt_token.h"

#define MEDIUS_TOKEN_SECTION(name) __attribute__((section(".medius_token_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_token_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

#define RT_INVALID_PARAM 2

extern void *memset(void *pointer, int value, unsigned int size);
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern int rt_msg_set_u2byte(unsigned char *buffer, unsigned short value);
extern int rt_memory_allocate_init_zero(void **pointer, unsigned long size);
extern int rt_memory_free(void **pointer);

int MEDIUS_TOKEN_SECTION(rt_token_start) rt_token_start(RT_TOKEN_SYSTEM_INFO **pTokenSystem)
{
    if (!*pTokenSystem) {
        if (rt_memory_allocate_init_zero((void **)pTokenSystem, sizeof(RT_TOKEN_SYSTEM_INFO))) return RT_TOKEN_MEM_ALLOC;
        memset(*pTokenSystem, 0, sizeof(RT_TOKEN_SYSTEM_INFO));
        return 0;
    }
    return RT_TOKEN_ALREADY_INIT;
}

void MEDIUS_TOKEN_SECTION(rt_token_shutdown) rt_token_shutdown(RT_TOKEN_SYSTEM_INFO **pTokenSystem)
{
    if (*pTokenSystem) {
        rt_token_destroy_table(*pTokenSystem);
        rt_memory_free((void **)pTokenSystem);
        *pTokenSystem = 0;
    }
}

int MEDIUS_TOKEN_SECTION(rt_token_is_valid) rt_token_is_valid(RT_TOKEN_ID tokenID)
{
    if (tokenID >= RT_TOKEN_NO_OWNER) return 0;
    return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/rt_token", func_01EABFE0);

void MEDIUS_TOKEN_SECTION(rt_token_free_owner) rt_token_free_owner(unsigned int OwnerID, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    RT_TOKEN_ID tokenID;

    if (!pTokenSystem) rt_token_start(&pTokenSystem);
    if (OwnerID == RT_TOKEN_NO_OWNER) return;
    if (!pTokenSystem->num_tokens) return;
    for (tokenID = 0; tokenID < pTokenSystem->max_tokens; tokenID++) {
        if (pTokenSystem->p_token_info_array[tokenID].ownerID == OwnerID)
            rt_token_remove_ownership(tokenID, pTokenSystem);
    }
}

void MEDIUS_TOKEN_SECTION(rt_token_check_ownership) rt_token_check_ownership(RT_TOKEN_ID tokenID, unsigned int *pTokenOwnerID, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    if (!pTokenSystem) rt_token_start(&pTokenSystem);
    if (!pTokenSystem->num_tokens || tokenID >= pTokenSystem->max_tokens
        || pTokenSystem->p_token_info_array[tokenID].ownerID == RT_TOKEN_NO_OWNER) {
        *pTokenOwnerID = RT_TOKEN_NO_OWNER;
    } else {
        *pTokenOwnerID = pTokenSystem->p_token_info_array[tokenID].ownerID;
    }
}

int MEDIUS_TOKEN_SECTION(rt_token_grant_ownership) rt_token_grant_ownership(RT_TOKEN_ID tokenID, unsigned int *pClientID, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    if (!pTokenSystem) rt_token_start(&pTokenSystem);
    if (*pClientID == RT_TOKEN_NO_OWNER) return RT_TOKEN_RESULT_INVALID_PARAM;
    if (!pTokenSystem->max_tokens) {
        if (rt_token_create_table(tokenID, pTokenSystem)) return RT_TOKEN_MEM_ALLOC;
        rt_token_add_ownership(tokenID, *pClientID, pTokenSystem);
        return 0;
    }
    if (tokenID >= pTokenSystem->max_tokens) {
        if (rt_token_expand_table(tokenID, pTokenSystem)) return RT_TOKEN_MEM_ALLOC;
        rt_token_add_ownership(tokenID, *pClientID, pTokenSystem);
        return 0;
    }
    if (pTokenSystem->p_token_info_array[tokenID].ownerID == RT_TOKEN_NO_OWNER) {
        rt_token_add_ownership(tokenID, *pClientID, pTokenSystem);
        return 0;
    }
    *pClientID = pTokenSystem->p_token_info_array[tokenID].ownerID;
    return RT_TOKEN_RESULT_INVALID_PARAM;
}

int MEDIUS_TOKEN_SECTION(rt_token_release_ownership) rt_token_release_ownership(RT_TOKEN_ID tokenID, unsigned int ClientID, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    int result;
    if (!pTokenSystem) rt_token_start(&pTokenSystem);
    if (ClientID == RT_TOKEN_NO_OWNER) return 56002;
    if (pTokenSystem->num_tokens) {
        if (tokenID >= pTokenSystem->max_tokens) {
            __asm__(""); // fake match: scheduling
            return 56002;
        } else {
            if (pTokenSystem->p_token_info_array[tokenID].ownerID != ClientID) return 56002;
            rt_token_remove_ownership(tokenID, pTokenSystem);
            result = 0;
        }
        return result;
    }
    return 56002;
}

int MEDIUS_TOKEN_SECTION(rt_token_update_ownership) rt_token_update_ownership(RT_TOKEN_ID tokenID, unsigned int ownerID, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    if (!pTokenSystem) rt_token_start(&pTokenSystem);
    if (!pTokenSystem->max_tokens) {
        if (ownerID != RT_TOKEN_NO_OWNER) {
            if (rt_token_create_table(tokenID, pTokenSystem)) return 56004;
            rt_token_add_ownership(tokenID, ownerID, pTokenSystem);
            __asm__(""); // fake match: scheduling
            return 0;
        }
    } else if (tokenID >= pTokenSystem->max_tokens) {
        if (ownerID != RT_TOKEN_NO_OWNER) {
            if (rt_token_expand_table(tokenID, pTokenSystem)) return 56004;
            rt_token_add_ownership(tokenID, ownerID, pTokenSystem);
            __asm__(""); // fake match: scheduling
            return 0;
        }
    } else if (pTokenSystem->p_token_info_array[tokenID].ownerID == RT_TOKEN_NO_OWNER) {
        if (ownerID != RT_TOKEN_NO_OWNER) {
            rt_token_add_ownership(tokenID, ownerID, pTokenSystem);
            __asm__(""); // fake match: scheduling
            return 0;
        }
    } else if (ownerID == RT_TOKEN_NO_OWNER) {
        rt_token_remove_ownership(tokenID, pTokenSystem);
        return 0;
    } else {
        pTokenSystem->p_token_info_array[tokenID].ownerID = ownerID;
    }
    return 0;
}

void MEDIUS_TOKEN_SECTION(rt_token_list_check_ownership) rt_token_list_check_ownership(unsigned char *pList, unsigned int nBytes, unsigned int firstID, unsigned short *pOwners, unsigned int *pCount, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    unsigned short n;
    unsigned int byte;
    unsigned int bit;
    unsigned int id;
    unsigned char mask;

    if (!pList) return;
    if (!pTokenSystem) rt_token_start(&pTokenSystem);
    if (!pTokenSystem->num_tokens || firstID >= pTokenSystem->max_tokens) {
        *pOwners = RT_TOKEN_NO_OWNER;
        *pCount = 1;
        return;
    }
    n = 0;
    for (byte = 0; byte < nBytes; byte++) {
        id = byte * 8 + firstID;
        for (bit = 0; bit < 8; bit++) {
            mask = 1 << bit;
            if (pList[byte] & mask) {
                unsigned short t = id;
                if (t >= pTokenSystem->max_tokens)
                    pOwners[n] = RT_TOKEN_NO_OWNER;
                else
                    pOwners[n] = pTokenSystem->p_token_info_array[t].ownerID;
                n++;
            }
            id++;
        }
    }
    *pCount = n;
}

int MEDIUS_TOKEN_SECTION(rt_token_list_grant_ownership) rt_token_list_grant_ownership(unsigned char *pList, unsigned int nBytes, unsigned int firstID, unsigned int ClientID, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    unsigned short n = 0;
    unsigned short last;
    unsigned int byte;
    unsigned int bit;
    unsigned int id;
    unsigned char b;
    unsigned char mask;

    if (!pList) return 56002;
    if (!pTokenSystem) rt_token_start(&pTokenSystem);
    last = nBytes * 8 + firstID - 1;
    if (!(unsigned short)pTokenSystem->max_tokens) {
        if (rt_token_create_table(last, pTokenSystem)) return 56004;
    }
    if (last >= pTokenSystem->max_tokens) {
        if (rt_token_expand_table(last, pTokenSystem)) return 56004;
    }
    for (byte = 0; byte < nBytes; byte++) {
        id = byte * 8 + firstID;
        for (bit = 0; bit < 8; bit++) {
            b = pList[byte];
            mask = 1 << bit;
            if (b & mask) {
                if (pTokenSystem->p_token_info_array[(unsigned short)id].ownerID == RT_TOKEN_NO_OWNER) {
                    rt_token_add_ownership((unsigned short)id, ClientID, pTokenSystem);
                    n++;
                } else {
                    pList[byte] = b & ~mask;
                }
            }
            id++;
        }
    }
    return n ? 0 : 56002;
}

int MEDIUS_TOKEN_SECTION(rt_token_list_release_ownership) rt_token_list_release_ownership(unsigned char *pList, unsigned int nBytes, unsigned int firstID, unsigned int ClientID, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    unsigned int byte;
    unsigned int bit;
    unsigned char *p;
    unsigned int id;
    unsigned char b;
    unsigned char mask;

    if (!pList) return 56002;
    if (!pTokenSystem) rt_token_start(&pTokenSystem);
    if (!pTokenSystem->num_tokens || firstID >= pTokenSystem->max_tokens) return 56002;
    byte = 0;
    goto test;
loop:
    do {
        b = *p;
        mask = 1 << bit;
        if (b & mask) {
            unsigned short t = id;
            if (t <= pTokenSystem->max_tokens - 1
                && pTokenSystem->p_token_info_array[t].ownerID == ClientID) {
                rt_token_remove_ownership(t, pTokenSystem);
            } else {
                *p = b & ~mask;
            }
        }
        id++;
        bit++;
    } while (bit < 8);
    __asm__ volatile("" :: "r"(p)); // fake match: scheduling
    byte++;
test:
    id = byte * 8 + firstID;
    bit = 0;
    p = pList + byte;
    if (byte < nBytes) goto loop;
    return 0;
}

int MEDIUS_TOKEN_SECTION(rt_token_list_update_ownership) rt_token_list_update_ownership(unsigned char *pList, unsigned int nBytes, unsigned int firstID, unsigned short *pOwners, unsigned int mode, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    unsigned short n;
    unsigned short last;
    unsigned short owner = 0;
    unsigned short t;
    unsigned char mask;
    unsigned int byte;
    unsigned int bit;
    unsigned int id;

    if (!pTokenSystem) rt_token_start(&pTokenSystem);
    last = nBytes * 8 + firstID - 1;
    if (!pTokenSystem->max_tokens) {
        if (rt_token_create_table(last, pTokenSystem)) return RT_TOKEN_MEM_ALLOC;
    }
    if (last >= pTokenSystem->max_tokens) {
        if (rt_token_expand_table(last, pTokenSystem)) return RT_TOKEN_MEM_ALLOC;
    }
    if (mode == 1) owner = pOwners[0];
    n = 0;
    for (byte = 0; byte < nBytes; byte++) {
        id = byte * 8 + firstID;
        for (bit = 0; bit < 8; bit++) {
            mask = 1 << bit;
            if (pList[byte] & mask) {
                t = id;
                if (mode >= 2) owner = pOwners[n];
                if (pTokenSystem->p_token_info_array[t].ownerID == RT_TOKEN_NO_OWNER) {
                    if (owner != RT_TOKEN_NO_OWNER) rt_token_add_ownership(t, owner, pTokenSystem);
                } else if (owner == RT_TOKEN_NO_OWNER) {
                    rt_token_remove_ownership(t, pTokenSystem);
                } else {
                    pTokenSystem->p_token_info_array[t].ownerID = owner;
                }
                n++;
            }
            id++;
        }
    }
    return 0;
}

int MEDIUS_TOKEN_SECTION(rt_token_create_table) rt_token_create_table(unsigned int tokenCount, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    int result;
    unsigned int i;

    if (!pTokenSystem) return RT_TOKEN_RESULT_INVALID_PARAM;
    pTokenSystem->max_tokens = tokenCount / 16 * 16 + 16;
    rt_memory_free((void **)&pTokenSystem->p_token_info_array);
    if (rt_memory_allocate_init_zero((void **)&pTokenSystem->p_token_info_array, pTokenSystem->max_tokens * sizeof(RT_TOKEN_DATA))) {
        __asm__(""); // fake match: scheduling
        result = RT_TOKEN_MEM_ALLOC;
    } else {
        for (i = 0; i < pTokenSystem->max_tokens; i++) {
            pTokenSystem->p_token_info_array[i].ownerID = RT_TOKEN_NO_OWNER;
        }
        result = 0;
    }
    return result;
}

int MEDIUS_TOKEN_SECTION(rt_token_expand_table) rt_token_expand_table(unsigned int tokenCount, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    void *pOld;
    int size;

    if (!pTokenSystem) return RT_TOKEN_RESULT_INVALID_PARAM;
    if (rt_memory_allocate_init_zero(&pOld, pTokenSystem->max_tokens * sizeof(RT_TOKEN_DATA))) return RT_TOKEN_MEM_ALLOC;
    size = pTokenSystem->max_tokens * sizeof(RT_TOKEN_DATA);
    memcpy(pOld, pTokenSystem->p_token_info_array, size);
    rt_memory_free((void **)&pTokenSystem->p_token_info_array);
    if (rt_token_create_table(tokenCount, pTokenSystem)) return RT_TOKEN_MEM_ALLOC;
    memcpy(pTokenSystem->p_token_info_array, pOld, size);
    rt_memory_free(&pOld);
    return 0;
}

void MEDIUS_TOKEN_SECTION(rt_token_destroy_table) rt_token_destroy_table(RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    if (!pTokenSystem) return;
    if (pTokenSystem->p_token_info_array) rt_memory_free((void **)&pTokenSystem->p_token_info_array);
    pTokenSystem->p_token_info_array = 0;
    pTokenSystem->max_tokens = 0;
    pTokenSystem->num_tokens = 0;
}

void MEDIUS_TOKEN_SECTION(rt_token_add_ownership) rt_token_add_ownership(RT_TOKEN_ID tokenID, unsigned int ownerID, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    if (!pTokenSystem) return;
    if (!pTokenSystem->max_tokens) return;
    if (!pTokenSystem->p_token_info_array) return;
    pTokenSystem->p_token_info_array[tokenID].ownerID = ownerID;
    pTokenSystem->num_tokens++;
}

void MEDIUS_TOKEN_SECTION(rt_token_remove_ownership) rt_token_remove_ownership(RT_TOKEN_ID tokenID, RT_TOKEN_SYSTEM_INFO *pTokenSystem)
{
    // Indexed in place on purpose: a local RT_TOKEN_DATA pointer (&array[tokenID] or
    // array + tokenID) makes 2.96 emit the address addu with its operands swapped.
    if (pTokenSystem->p_token_info_array[tokenID].ownerID == RT_TOKEN_NO_OWNER) return;
    pTokenSystem->p_token_info_array[tokenID].state = 0;
    pTokenSystem->p_token_info_array[tokenID].ownerID = RT_TOKEN_NO_OWNER;
    pTokenSystem->num_tokens--;
    if (!pTokenSystem->num_tokens) rt_token_destroy_table(pTokenSystem);
}

int MEDIUS_TOKEN_SECTION(rt_token_build_token_msg) rt_token_build_token_msg(unsigned char *p_buffer, unsigned int max_buffer_len, unsigned int *pMsgLen,
                             unsigned char MsgType, unsigned short TokenID, unsigned int OwnerID)
{
    unsigned char msg[512];
    unsigned char *p = msg;
    unsigned int len;

    if (!((unsigned char)(MsgType - 1) < 3 || MsgType == 7 || MsgType == 8 || MsgType == 10 || MsgType == 9))
        return RT_INVALID_PARAM;
    *p++ = MsgType;
    rt_msg_set_u2byte(p, TokenID);
    p += 2;
    len = 3;
    if (MsgType == 7) {
        rt_msg_set_u2byte(p, OwnerID);
        len = 5;
    }
    if (len > max_buffer_len || !p_buffer) return RT_INVALID_PARAM;
    memcpy(p_buffer, msg, len);
    *pMsgLen = len;
    return 0;
}

int MEDIUS_TOKEN_SECTION(rt_token_build_token_list_msg) rt_token_build_token_list_msg(unsigned char *p_buffer, unsigned int max_buffer_len, unsigned int *pMsgLen,
                                  unsigned char MsgType, unsigned int TokenID, unsigned char Count,
                                  unsigned char *pList, unsigned short *pOwners, unsigned int nOwners)
{
    unsigned char msg[512];
    unsigned char *p = msg;
    unsigned int len;
    unsigned char c;

    if (!((unsigned char)(MsgType - 11) < 2 || MsgType == 14 || MsgType == 13 || MsgType == 4 || MsgType == 5 || MsgType == 6))
        return 2;
    *p++ = MsgType;
    c = Count | 0x80;
    if (!TokenID) c = Count;
    *p++ = c;
    len = 2;
    if (TokenID) {
        rt_msg_set_u2byte(p, TokenID);
        p += 2;
        len = 4;
    }
    memcpy(p, pList, Count);
    p += Count;
    len += Count;
    if (MsgType == 11) {
        unsigned int bytes;
        if (!pOwners) return 2;
        if (!nOwners) return 2;
        if (nOwners >= 2) {
            rt_msg_set_u2byte(p, nOwners);
            p += 2;
            len += 2;
        }
        bytes = nOwners * 2;
        if (!(len + bytes < max_buffer_len)) return 2;
        memcpy(p, pOwners, bytes);
        len += bytes;
    }
    if (len > max_buffer_len || !p_buffer) return 2;
    memcpy(p_buffer, msg, len);
    *pMsgLen = len;
    return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/rt_util/rt_token", func_01EACE98);
