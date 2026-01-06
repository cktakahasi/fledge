#include "demo.h"
#include <logger.h>
#include <reading.h>
#include <reading_set.h>
#include <iostream>
#include <sstream>

using namespace std;

DemoNorth::DemoNorth(ConfigCategory* config) 
    : m_config(config), m_sentReadings(0)
{
    fprintf(stderr, "DEBUG: DemoNorth constructor called\n");

    if (config)
    {
        m_name = config->getName();
        fprintf(stderr, "DEBUG: DemoNorth initialized with name: %s\n", m_name.c_str());
        Logger::getLogger()->info("DemoNorth initialized with name: %s", m_name.c_str());
    }
    else
    {
        m_name = "demo";
        fprintf(stderr, "DEBUG: DemoNorth initialized with default name: %s (config is NULL)\n", m_name.c_str());
        Logger::getLogger()->warn("DemoNorth initialized with default name: %s (config is NULL)", m_name.c_str());
    }
}

DemoNorth::~DemoNorth()
{
    fprintf(stderr, "DEBUG: DemoNorth destructor called - Total readings sent: %lu\n", m_sentReadings);
    Logger::getLogger()->info("DemoNorth destructor called - Total readings sent: %lu", m_sentReadings);
}

void DemoNorth::send(const string& asset,
                     const string& datapoint,
                     const string& value)
{
    fprintf(stderr, "DEBUG: Sending - asset=%s, datapoint=%s, value=%s\n",
            asset.c_str(), datapoint.c_str(), value.c_str());
    Logger::getLogger()->info("DemoNorth: Sending - asset=%s, datapoint=%s, value=%s",
                              asset.c_str(), datapoint.c_str(), value.c_str());
}

uint32_t DemoNorth::send(const vector<Reading *>& readings)
{
    fprintf(stderr, "DEBUG: DemoNorth::send called with %lu readings\n", readings.size());
    Logger::getLogger()->debug("DemoNorth::send called with %lu readings", readings.size());

    uint32_t sent = 0;

    for (const auto& reading : readings)
    {
        if (!reading)
        {
            fprintf(stderr, "DEBUG: Encountered a NULL reading\n");
            Logger::getLogger()->warn("DemoNorth::send encountered a NULL reading");
            continue;
        }

        string asset = reading->getAssetName();
        fprintf(stderr, "DEBUG: Processing asset: %s\n", asset.c_str());
        Logger::getLogger()->debug("Processing asset: %s", asset.c_str());

        const vector<Datapoint*>& datapoints = reading->getReadingData();
        fprintf(stderr, "DEBUG: Asset %s has %lu datapoints\n", asset.c_str(), datapoints.size());
        Logger::getLogger()->debug("Asset %s has %lu datapoints", asset.c_str(), datapoints.size());

        for (const auto& dp : datapoints)
        {
            if (dp)
            {
                string name = dp->getName();
                DatapointValue& value = dp->getData();
                fprintf(stderr, "DEBUG: Datapoint - name=%s, value=%s\n", name.c_str(), value.toString().c_str());
                send(asset, name, value.toString());
                sent++;
            }
        }
    }

    m_sentReadings += sent;

    fprintf(stderr, "DEBUG: DemoNorth::send completed - Sent %u datapoints (Total: %lu)\n", sent, m_sentReadings);
    Logger::getLogger()->info("DemoNorth::send completed - Sent %u datapoints (Total: %lu)", 
                              sent, m_sentReadings);

    return sent;
}