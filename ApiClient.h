#ifndef APICLIENT_H
#define APICLIENT_H

#include <string>
#include "json.hpp"

class ApiClient {
    public:
        explicit ApiClient(const std::string& cacheDir = "cache");
        nlohmann::json get(const std::string& endpoint, const std::string& query,
                       bool forceRefresh = false);

    private:
        std::string runCurl(const std::string& url) const;
        std::string cachePath(const std::string& url) const;

        std::string baseUrl_;
        std::string cacheDir_;
};

#endif