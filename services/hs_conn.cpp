//
// Created by 1877365685 on 2025/9/28.
//

#include "hs_conn.h"

// 构造完整 URL
std::string hs_conn::apiUrl(const std::string &path) const {
    return "/api/v1" + path;
}

hs_conn::hs_conn()
        : domain("localhost") {
    client = HttpClient::newHttpClient("http://" + domain + ":" + std::to_string(port));
}

hs_conn::hs_conn(std::string _domain, uint16_t _port)
        : domain(std::move(_domain)), port(_port) {
    client = HttpClient::newHttpClient("http://" + domain + ":" + std::to_string(port));
}

hs_conn::~hs_conn() = default;

void hs_conn::set_apikey(const std::string &key) {
    apikey = key;
}

// 辅助函数：将持续时间（例如 "5m"）转换为 RFC 3339 时间戳
std::string durationToRFC3339(const std::string& duration) {
    // 解析持续时间（假设格式如 "5m"、"1h" 等）
    int value = std::stoi(duration.substr(0, duration.size() - 1));
    char unit = duration.back();

    std::chrono::seconds seconds;
    if (unit == 's') {
        seconds = std::chrono::seconds(value);
    } else if (unit == 'm') {
        seconds = std::chrono::minutes(value);
    } else if (unit == 'h') {
        seconds = std::chrono::hours(value);
    } else {
        throw std::invalid_argument("不支持的持续时间单位: " + std::string(1, unit));
    }

    auto now = std::chrono::system_clock::now();
    auto expiration_time = now + seconds;
    auto time_t = std::chrono::system_clock::to_time_t(expiration_time);

    std::stringstream ss;
    ss << std::put_time(std::gmtime(&time_t), "%Y-%m-%dT%H:%M:%SZ");
    return ss.str();
}

std::string hs_conn::gen_preauthkey(const std::string &user,
                                    bool reusable,
                                    bool ephemeral,
                                    const std::string &expiration) {
    Json::Value jsonBody(Json::objectValue);
    jsonBody["user"] = user;
    jsonBody["reusable"] = reusable;
    jsonBody["ephemeral"] = ephemeral;
    if (!expiration.empty()) {
        try {
            jsonBody["expiration"] = durationToRFC3339(expiration);
        } catch (const std::exception &e) {
            std::cerr << "无效的过期时间格式: " << e.what() << std::endl;
            return {};
        }
    }

    auto req = HttpRequest::newHttpJsonRequest(jsonBody);
    req->setPath(apiUrl("/preauthkey"));
    req->setMethod(Post); // 指定post请求方式
    req->addHeader("Authorization", "Bearer " + apikey);

    auto [result, resp] = client->sendRequest(req);
    if (result != ReqResult::Ok || !resp) {
        std::cerr << "无法调用 Headscale API: " << result << std::endl;
        return {};
    }

    auto json = *resp->getJsonObject();
    if (json.isNull() || !json.isMember("preAuthKey") || !json["preAuthKey"].isString()) {
        std::cerr << "无效响应: " << resp->getBody() << std::endl;
        return {};
    }

    return json["preAuthKey"].asString();
}

std::string hs_conn::get_ip_prefix() {
    auto req = HttpRequest::newHttpRequest();
    req->setPath(apiUrl("/routes"));
    req->setMethod(Get);
    req->addHeader("Authorization", "Bearer " + apikey);

    auto [result, resp] = client->sendRequest(req);
    if (result != ReqResult::Ok || !resp) {
        std::cerr << "Failed to get routes: " << result << std::endl;
        return {};
    }

    auto json = *resp->getJsonObject();
    if (json.isNull() || !json.isMember("routes") || !json["routes"].isArray() || json["routes"].empty()) {
        std::cerr << "Invalid routes response: " << resp->getBody() << std::endl;
        return {};
    }

    const auto& firstRoute = json["routes"][0];
    if (!firstRoute.isMember("prefix") || !firstRoute["prefix"].isString()) {
        std::cerr << "No prefix found in first route" << std::endl;
        return {};
    }

    return firstRoute["prefix"].asString();
}