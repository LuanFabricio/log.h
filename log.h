#ifndef __LOG_H__
#define __LOG_H__

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdio.h>

#define ANSI_COLOR_FG_BLUE 	"\x1b[34m"
#define ANSI_COLOR_FG_RED 	"\x1b[31m"
#define ANSI_COLOR_FG_YELLOW 	"\x1b[33m"
#define ANSI_COLOR_BG_BLUE 	"\x1b[37;44m"
#define ANSI_COLOR_BG_RED 	"\x1b[37;41m"
#define ANSI_COLOR_BG_YELLOW 	"\x1b[37;43m"
#define ANSI_COLOR_RESET 	"\x1b[0m"

typedef struct {
	FILE** items;
	uint32_t size, capacity;
} Log_File_Array;

typedef struct {
	Log_File_Array files;
} Log_Config;

typedef enum {
	LOG_LABEL_NONE,
	LOG_LABEL_INFO,
	LOG_LABEL_WARNING,
	LOG_LABEL_ERROR,
} Log_Label;

const char* log_cstr_label(const Log_Label label);
const char* log_cstr_label_fg_color(const Log_Label label);
void log_config_setup(Log_Config cfg);
void log_config_append(Log_Config* cfg, FILE* file);

#define _log_format(file, label, ...)\
	do {\
		const char* FG_COLOR = log_cstr_label_fg_color(label);\
		if (label != LOG_LABEL_NONE) {\
			fprintf(\
				file,\
				"%s["\
				ANSI_COLOR_RESET\
				"%s"\
				"%s|%s:%s:%d]"\
				ANSI_COLOR_RESET,\
				FG_COLOR,\
				log_cstr_label(label),\
				FG_COLOR,\
				__FILE__, __FUNCTION__, __LINE__\
			);\
		}\
		fprintf(file, __VA_ARGS__);\
		if (label != LOG_LABEL_NONE) {\
			fprintf(file, ANSI_COLOR_RESET);\
		}\
		fflush(file);\
	} while(0)

#define log_format(label, ...)\
	do { \
		for (uint32_t i = 0; i < __log_config.files.size; i++) { \
			FILE* file = __log_config.files.items[i]; \
			if (file == NULL) { file = stdout; } \
			_log_format(file, label, __VA_ARGS__); \
		} \
	} while(0)

#define log_panic(...)\
	do {\
		log_format(LOG_LABEL_ERROR, __VA_ARGS__);\
		assert(false);\
	} while(0)

#ifdef LOG_H_IMPLEMENTATION
static Log_Config __log_config = {0};

const char* log_cstr_label(const Log_Label label)
{
	switch (label) {
		case LOG_LABEL_INFO: return ANSI_COLOR_BG_BLUE"INFO"ANSI_COLOR_RESET;
		case LOG_LABEL_WARNING: return ANSI_COLOR_BG_YELLOW"WARNING"ANSI_COLOR_RESET;
		case LOG_LABEL_ERROR: return ANSI_COLOR_BG_RED"ERROR"ANSI_COLOR_RESET;
		case LOG_LABEL_NONE: break;
	}

	return "";
}

const char* log_cstr_label_fg_color(const Log_Label label)
{
	switch (label) {
		case LOG_LABEL_INFO: return ANSI_COLOR_FG_BLUE;
		case LOG_LABEL_WARNING: return ANSI_COLOR_FG_YELLOW;
		case LOG_LABEL_ERROR: return ANSI_COLOR_FG_RED;
		case LOG_LABEL_NONE: break;
	}

	return "";
}

void log_config_setup(Log_Config cfg)
{
	if (cfg.files.items == NULL) {
		log_format(LOG_LABEL_WARNING, "`cfg.files.items` is a `NULL` ptr. The `files` remains the same.\n");
		return;
	}
	__log_config = cfg;
}

void log_config_append(Log_Config *cfg, FILE* file)
{
	Log_File_Array *file_array = &(cfg->files);
	if ((file_array->size + 1) >= file_array->capacity) {
		log_format(LOG_LABEL_WARNING, "`files` is full \n");
		return;
	}

	if (file == NULL) {
		log_format(LOG_LABEL_WARNING, "`file` is a `NULL` ptr.\n");
		return;
	}

	file_array->items[file_array->size++] = file;
}

#endif

#endif
