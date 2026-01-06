#include <plugin_api.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <string>
#include <logger.h>
#include <plugin_exception.h>
#include <iostream>
#include <config_category.h>
#include <reading.h>
#include <reading_set.h>
#include <version.h>



using namespace std;

#ifndef QUOTE
#define QUOTE(...) #__VA_ARGS__
#endif

#define PLUGIN_NAME "demo"

#include "demo.h"

/**
 * Default configuration
 */
static const char *default_config = QUOTE({
    "plugin": {
        "description": "Demo North Plugin",
        "type": "string",
        "default": PLUGIN_NAME,
        "readonly": "true"
    }
});

extern "C" {

/**
 * Plugin information structure
 */
PLUGIN_INFORMATION *plugin_info()
{
    static PLUGIN_INFORMATION info = {
        PLUGIN_NAME,              // Name
        VERSION,                  // Version
        0,                        // Flags
        PLUGIN_TYPE_NORTH,        // Type
        "1.0.0",                  // Interface version
        default_config            // Default configuration
    };
    return &info;
}

/**
 * Plugin initialization
 */
PLUGIN_HANDLE plugin_init(ConfigCategory *config)
{
    DemoNorth *demo = nullptr;

    try
    {
        demo = new DemoNorth(config);
        Logger::getLogger()->info("%s north plugin initialized", PLUGIN_NAME);
    }
    catch (exception& e)
    {
        Logger::getLogger()->error("Failed to initialize %s north plugin: %s", 
                                   PLUGIN_NAME, e.what());
        return nullptr;
    }

    return static_cast<PLUGIN_HANDLE>(demo);
}

/**
 * Send readings to the north destination
 */
uint32_t plugin_send(PLUGIN_HANDLE handle, const vector<Reading *>& readings)
{
    DemoNorth *demo = static_cast<DemoNorth *>(handle);
    
    if (!demo)
    {
        Logger::getLogger()->error("%s north plugin handle is NULL", PLUGIN_NAME);
        return 0;
    }

    return demo->send(readings);
}

/**
 * Shutdown the plugin
 */
void plugin_shutdown(PLUGIN_HANDLE handle)
{
    DemoNorth *demo = static_cast<DemoNorth *>(handle);
    
    if (demo)
    {
        delete demo;
        Logger::getLogger()->info("%s north plugin shutdown", PLUGIN_NAME);
    }
}

} // extern "C"