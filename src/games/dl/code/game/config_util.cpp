#include "common.h"
#include "game_section.h"
#include "../include/types.h"

extern "C" double atof(const char *);
unsigned char *ConfigUtil_ReadNumber(unsigned char *word, float &number) __asm__("ConfigUtil_ReadNumber");
inline bool isDigit(int c)
{
	return (unsigned int)(c - 0x30) < 10;
}


typedef struct configUtilCodexElement {
	/* 0x00 */ char m_word[0x38];
	/* 0x38 */ unsigned int m_length;
	/* 0x3c */ int m_word_val;
} configUtilCodexElement_t;
typedef struct configUtilCodex {
	/* 0x00 */ configUtilCodexElement_t *m_elems;
	/* 0x04 */ unsigned int m_num_elems;
	/* 0x08 */ unsigned int m_max_elems;
	/* 0x0c */ unsigned int m_pad[2];
} configUtilCodex_t;
extern "C" int strncmp(const char *, const char *, unsigned int);
unsigned char *ConfigUtil_ReadLine(unsigned char *input, unsigned char *buff, unsigned int buff_size) __asm__("ConfigUtil_ReadLine");
unsigned char *ConfigUtil_ReadWord(unsigned char *word, configUtilCodex_t *codex, int &key_word) __asm__("ConfigUtil_ReadWord");
inline bool isAlpha(int c)
{
	return (unsigned int)(c - 0x41) < 26 || (unsigned int)(c - 0x61) < 26;
}

struct ConfigUtil_File { // 0x10
	/* 0x00 */ unsigned char *m_data;
	/* 0x04 */ unsigned char *m_ptr;
	/* 0x08 */ u32 m_data_size;
	/* 0x0c */ u32 m_pad;
};
struct ConfigUtil_OutputElement { // 0x28
	/* 0x00 */ int m_bracket;
	/* 0x04 */ int m_word;
	/* 0x08 */ int m_valid_value;
	/* 0x0c */ float m_value;
	/* 0x10 */ unsigned char *m_text;
	/* 0x14 */ int m_text_len;
	/* 0x18 */ unsigned char *m_subtext;
	/* 0x1c */ int m_subtext_len;
	/* 0x20 */ unsigned char *m_UID;
	/* 0x24 */ int m_UID_len;
};
struct ConfigUtil_Output { // 0x14
	/* 0x00 */ ConfigUtil_OutputElement *m_elems;
	/* 0x04 */ u32 m_num_elems;
	/* 0x08 */ u32 m_max_elems;
	/* 0x0c */ u32 m_pad[2];
};
u32 ConfigUtil_ParseLine(ConfigUtil_File *file, configUtilCodex_t *codex, ConfigUtil_Output *output) __asm__("ConfigUtil_ParseLine");

#define CU_IS_NAME_START(c) (((c) >= 0x41 && (c) <= 0x5a) || ((c) >= 0x61 && (c) <= 0x7a) || (c) == 0x5f)
#define CU_IS_DIGIT(c) ((c) >= 0x30 && (c) <= 0x39)
#define CU_CLEAR_ELEM(n) \
	output->m_elems[n].m_word = -1; \
	output->m_elems[n].m_value = 0.0f; \
	output->m_elems[n].m_bracket = 0; \
	output->m_elems[n].m_valid_value = 0; \
	output->m_elems[n].m_text = 0; \
	output->m_elems[n].m_text_len = 0; \
	output->m_elems[n].m_subtext = 0; \
	output->m_elems[n].m_subtext_len = 0; \
	output->m_elems[n].m_UID = 0; \
	output->m_elems[n].m_UID_len = 0;
/* CU_CLEAR_ELEM: empties output element n */

GAME_SECTION(ConfigUtil_ParseLine) u32 ConfigUtil_ParseLine(ConfigUtil_File *file, configUtilCodex_t *codex, ConfigUtil_Output *output)
{
	unsigned char data[256];
	unsigned char elem_types[256];
	float elem_vals[256];
	unsigned char *elem_text_ptr[256];
	unsigned int elem_text_len[256];
	unsigned char *elem_subtext_ptr[256];
	unsigned int elem_subtext_len[256];
	unsigned char *elem_UID_ptr[256];
	unsigned int elem_UID_len[256];
	int key_word;
	float number;
	unsigned char *line;
	u32 cur_elem;
	u32 i;
	int inc_output;
	int bracket_mode;

	if (*file->m_ptr == 0) return 0;
	line = file->m_ptr;
	file->m_ptr = ConfigUtil_ReadLine(line, data, sizeof(data));
	cur_elem = 0;
	while (line < file->m_ptr) {
		while (*line == 0x20) line++;
		if (*line == 0x3b) {
			line++;
			while (*line != 0x3b && line < file->m_ptr) line++;
			if (line >= file->m_ptr) break;
			if (*line == 0x3b) line++;
		}
		elem_text_ptr[cur_elem] = 0;
		elem_text_len[cur_elem] = 0;
		elem_subtext_ptr[cur_elem] = 0;
		elem_subtext_len[cur_elem] = 0;
		elem_UID_ptr[cur_elem] = 0;
		elem_UID_len[cur_elem] = 0;
		if (CU_IS_NAME_START(*line)) {
			line = ConfigUtil_ReadWord(line, codex, key_word);
			if (key_word >= 0) {
				elem_types[cur_elem] = 0;
				elem_vals[cur_elem] = key_word;
				cur_elem++;
			}
			continue;
		}
		if (CU_IS_DIGIT(*line) || *line == 0x2e || *line == 0x2d) {
			number = 0.0f;
			line = ConfigUtil_ReadNumber(line, number);
			elem_types[cur_elem] = 1;
			elem_vals[cur_elem] = number;
			cur_elem++;
			continue;
		}
		switch (*line) {
		case 0:
			break;
		case 0x28: {
			unsigned char *sub_text = line + 1;
			if (CU_IS_NAME_START(*sub_text)) {
				elem_subtext_ptr[cur_elem] = sub_text;
				while (CU_IS_NAME_START(*sub_text) || CU_IS_DIGIT(*sub_text) || *sub_text == 0x2e || *sub_text == 0x2d || *sub_text == 0x20) {
					sub_text++;
					elem_subtext_len[cur_elem]++;
				}
			}
		}
			/* fall through */
		case 0x29:
			elem_types[cur_elem] = 2;
			elem_vals[cur_elem] = 1.0f;
			cur_elem++;
			line++;
			break;
		case 0x5b:
		case 0x5d:
			elem_types[cur_elem] = 2;
			elem_vals[cur_elem] = 2.0f;
			cur_elem++;
			line++;
			break;
		case 0x3c:
		case 0x3e:
			elem_types[cur_elem] = 2;
			elem_vals[cur_elem] = 3.0f;
			cur_elem++;
			line++;
			break;
		case 0x22:
			elem_types[cur_elem] = 3;
			elem_text_ptr[cur_elem] = line + 1;
			line++;
			while (*line != 0x22 && *line != 0) {
				if (*line == 0x5c && line[1] == 0x22) {
					line += 2;
					elem_text_len[cur_elem] += 2;
				} else {
					line++;
					elem_text_len[cur_elem]++;
				}
			}
			cur_elem++;
			if (*line == 0x22) line++;
			break;
		case 0x7b:
			elem_types[cur_elem] = 4;
			elem_UID_ptr[cur_elem] = line + 1;
			line++;
			while (*line != 0x7d && *line != 0) {
				line++;
				elem_UID_len[cur_elem]++;
			}
			cur_elem++;
			if (*line == 0x7d) line++;
			break;
		default:
			line++;
			break;
		}
	}
	if (file->m_ptr < line) file->m_ptr = line;
	output->m_num_elems = 0;
	bracket_mode = 0;
	inc_output = 0;
	CU_CLEAR_ELEM(0)
	for (i = 0; i < cur_elem; i++) {
		switch (elem_types[i]) {
		case 0:
			output->m_elems[output->m_num_elems].m_word = elem_vals[i];
			if (!bracket_mode) inc_output = 1;
			break;
		case 1:
			output->m_elems[output->m_num_elems].m_value = elem_vals[i];
			output->m_elems[output->m_num_elems].m_valid_value = 1;
			if (!bracket_mode) inc_output = 1;
			break;
		case 2:
			if (bracket_mode) {
				bracket_mode = 0;
				output->m_elems[output->m_num_elems].m_bracket = elem_vals[i];
				inc_output = 1;
			} else {
				bracket_mode = 1;
				output->m_elems[output->m_num_elems].m_subtext = elem_subtext_ptr[i];
				output->m_elems[output->m_num_elems].m_subtext_len = elem_subtext_len[i];
			}
			break;
		case 3:
			output->m_elems[output->m_num_elems].m_text = elem_text_ptr[i];
			output->m_elems[output->m_num_elems].m_text_len = elem_text_len[i];
			if (!bracket_mode) inc_output = 1;
			break;
		case 4:
			output->m_elems[output->m_num_elems].m_UID = elem_UID_ptr[i];
			output->m_elems[output->m_num_elems].m_UID_len = elem_UID_len[i];
			if (!bracket_mode) inc_output = 1;
			break;
		}
		if (inc_output) {
			inc_output = 0;
			output->m_num_elems++;
			CU_CLEAR_ELEM(output->m_num_elems)
		}
	}
	return 1;
}

GAME_SECTION(ConfigUtil_ReadLine) unsigned char *ConfigUtil_ReadLine(unsigned char *input, unsigned char *buff, unsigned int buff_size)
{
	int comment = 0;
	int quote = 0;
	unsigned int cnt;
	for (cnt = 0; cnt < buff_size - 1; cnt++) {
		if (*input == 0x22 && input[-1] != 0x5c) quote = !quote;
		if (*input == 0xa && !quote) break;
		if (*input == 0) break;
		if (*input == 0x3b) comment = !comment;
		if (*input != 0xd && !comment) *buff++ = *input;
		input++;
	}
	*buff = 0;
	unsigned char *ret = input + 1;
	if (!*input) ret = input;
	return ret;
}

GAME_SECTION(ConfigUtil_ReadWord) unsigned char *ConfigUtil_ReadWord(unsigned char *word, configUtilCodex_t *codex, int &key_word)
{
	unsigned int best_length;
	unsigned int idx;
	int c;
	key_word = -1;
	best_length = 0;
	for (idx = 0; idx < codex->m_num_elems; idx++) {
		if (best_length < codex->m_elems[idx].m_length) {
			if (strncmp((char *)word, codex->m_elems[idx].m_word, codex->m_elems[idx].m_length) == 0) {
				best_length = codex->m_elems[idx].m_length;
				key_word = codex->m_elems[idx].m_word_val;
			}
		}
	}
	while ((unsigned int)((c = *word) - 0x41) < 26 || (unsigned int)(c - 0x61) < 26 || (unsigned char)c == 0x5f || isDigit(c) || (unsigned char)c == 0x2e || (unsigned char)c == 0x2d) word++;
	return word;
}

GAME_SECTION(ConfigUtil_ReadNumber) unsigned char *ConfigUtil_ReadNumber(unsigned char *word, float &number)
{
	unsigned int c;
	number = atof((char *)word);
	while (isDigit(c = *word) || (unsigned char)c == 0x2e || (unsigned char)c == 0x2d) word++;
	return word;
}

JUNK_ASM(func_004FDCF0,
	"\tdaddu $2, $4, $0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x230\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");
