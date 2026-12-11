#include <stdlib.h>

#define LOG_H_IMPLEMENTATION
#include "log.h"

int main(void)
{
	Log_Config log_config = {
		.files = {
			.items = NULL,
			.size = 0,
			.capacity = 3,
		},
	};
	log_config.files.items = calloc(log_config.files.capacity, sizeof(*log_config.files.items));
	log_config_append(&log_config, stdout);
	const char* log_file = "/tmp/log.txt";
	log_config_append(&log_config, fopen(log_file, "a"));

	log_format(log_config, LOG_LABEL_INFO, "Logging INFO with log.h\n");
	log_format(log_config, LOG_LABEL_WARNING, "Logging WARNING with log.h\n");
	log_format(log_config, LOG_LABEL_ERROR, "Logging ERROR with log.h\n");
	log_format(log_config, LOG_LABEL_INFO, "Check log \"%s\"\n", log_file);

	log_panic(log_config, "Exiting with `panic` with log.h\n");

}
