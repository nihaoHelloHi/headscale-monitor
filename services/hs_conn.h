//
// Created by 1877365685 on 2025/9/28.
//

#ifndef HEADSCALE_MONITOR_HS_CONN_H
#define HEADSCALE_MONITOR_HS_CONN_H
#include <drogon/drogon.h>
#include <drogon/HttpClient.h>
#include <drogon/HttpAppFramework.h>
#include <iostream>
#include <jsoncpp/json/json.h>
#include <memory>

using namespace drogon;

class hs_conn {
private:
    std::string apikey;
    std::string domain;
    uint16_t port{8080};
    HttpClientPtr client;

    // 构造完整 URL
    std::string apiUrl(const std::string &path) const;

public:
    hs_conn();
    hs_conn(std::string _domain, uint16_t _port = 8080);
    ~hs_conn();

    void set_apikey(const std::string &key);

    std::string gen_preauthkey(const std::string &user,
                               bool reusable = true,
                               bool ephemeral = false,
                               const std::string &expiration = "5m");

    std::string get_ip_prefix();
};
#endif //HEADSCALE_MONITOR_HS_CONN_H