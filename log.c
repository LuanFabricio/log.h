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
	log_config_append(&log_config, fopen("/tmp/log.txt", "a"));
	log_config_setup(log_config);

	log_format(LOG_LABEL_INFO, "Logging INFO with log.h\n");
	log_format(LOG_LABEL_WARNING, "Logging WARNING with log.h\n");
	log_format(LOG_LABEL_ERROR, "Logging ERROR with log.h\n");

	log_panic("Exiting with `panic` with log.h\n");

}
