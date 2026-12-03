#include "ApiClient.h"
#include <cctype>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <sys/stat.h>

using namespace std;

ApiClient::ApiClient(const string& cacheDir) : 
    baseUrl_("https://api.openf1.org/v1/"),
    cacheDir_(cacheDir) {
        mkdir(cacheDir_.c_str(), 0755);
    }

string ApiClient::runCurl(const string& url) const {
    string cmd = "curl -s -m 15 \"" + url + "\"";
    FILE* pipe = popen(cmd.c_str(), "r");
    if(pipe == nullptr) {
        return "";
    }

    string output;
    char buffer[4096];
    while(fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        output += buffer;
    }
    pclose(pipe);
    return output;
}

string ApiClient::cachePath(const string& url) const {
    string name;
    for(size_t i = 0; i < url.size(); i++) {
        name += isalnum(static_cast<unsigned char>(url[i])) ? url[i] : '_';
    }
    return cacheDir_ + "/" + name + ".json";
}

nlohmann::json ApiClient::get(const string& endpoint, const string& query, bool forceRefresh) {
    string url = baseUrl_ + endpoint + "?" + query;
    string path = cachePath(url);

    if(!forceRefresh) {
        ifstream in(path);
        if(in) {
            stringstream ss;
            ss << in.rdbuf();
            nlohmann::json cached = nlohmann::json::parse(ss.str(), nullptr, false);
            if(cached.is_array()) {
                return cached;
            }
        }
    }

    string text = runCurl(url);
    nlohmann::json j = nlohmann::json::parse(text, nullptr, false);
    if(!j.is_array()) {
        cerr << "API request failed: " << url << "\n";
        return nlohmann::json::array();
    }

    if(!j.empty()){
        ofstream out(path);
        out << text;
    }
    return j;
}