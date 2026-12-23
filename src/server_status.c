#include "server_status.h"

#include <stdlib.h>

void free_server_status(struct server_status status)
{
	if (status.version_name) free(status.version_name);
	if (status.motd) free(status.motd);
	if (status.favicon) free(status.favicon);
	free(status.json);
}
