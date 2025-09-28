//
// Created by 1877365685 on 2025/9/28.
//

#ifndef HEADSCALE_MONITOR_KEY_CONTROLLER_H
#define HEADSCALE_MONITOR_KEY_CONTROLLER_H
#pragma once
#include <drogon/HttpSimpleController.h>
using namespace drogon;
class key_controller:public drogon::HttpSimpleController<key_controller>
{
public:
    virtual void asyncHandleHttpRequest(const HttpRequestPtr &req,
                                        std::function<void (const HttpResponsePtr &)> &&callback)override;
    PATH_LIST_BEGIN
        //list path definitions here;
        PATH_ADD("/key", Get);
    PATH_LIST_END
};

#endif //HEADSCALE_MONITOR_KEY_CONTROLLER_H
