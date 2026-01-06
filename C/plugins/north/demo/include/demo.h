#ifndef FLEDGE_NORTH_DEMO_H
#define FLEDGE_NORTH_DEMO_H

#include <string>
#include <vector>
#include <config_category.h>

// Forward declarations
class Reading;

class DemoNorth
{
public:
    explicit DemoNorth(ConfigCategory* config);
    ~DemoNorth();

    void send(const std::string& asset,
              const std::string& datapoint,
              const std::string& value);

    uint32_t send(const std::vector<Reading *>& readings);

private:
    std::string m_name;
    ConfigCategory* m_config;
    unsigned long m_sentReadings;
};

#endif
