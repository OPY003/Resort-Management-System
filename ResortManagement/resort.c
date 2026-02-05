#include <string.h>
#include "resort.h"

void initializeResort(Resort* resort, const char* name, const char* location)
{
    strncpy(resort->name, name, sizeof(resort->name) - 1);
    resort->name[sizeof(resort->name) - 1] = '\0';

    strncpy(resort->location, location, sizeof(resort->location) - 1);
    resort->location[sizeof(resort->location) - 1] = '\0';

    resort->serviceCount = 0;
}

void addService(Resort* resort, const char* serviceName)
{
    if (resort->serviceCount < MAX_SERVICES)
    {
        strncpy(resort->services[resort->serviceCount], serviceName, 49);
        resort->services[resort->serviceCount][49] = '\0';
        resort->serviceCount++;
    }
}
