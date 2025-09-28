//
// Created by tangmin on 2025/9/28.
//

#include "key_controller.h"
void key_controller::asyncHandleHttpRequest(const HttpRequestPtr &req,
                                      std::function<void (const HttpResponsePtr &)> &&callback)
{
    // 获取pre-cpu的key-manager
    // 直接调用get_key并发送
}