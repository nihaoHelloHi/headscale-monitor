//
// Created by 1877365685 on 2025/9/28.
//
#ifndef HEADSCALE_MONITOR_KEY_MANAGER_H
#define HEADSCALE_MONITOR_KEY_MANAGER_H

#include <iostream>
#include <queue>
#include <mutex>
#include <chrono>
#include <string>
using namespace std;

// pre-cpu
class key_manager {
public:
    key_manager();
    ~key_manager();

    // 获取当前可用的 key（懒生成）
    string get_key();

private:
    // 生成新的 key，并记录过期时间
    pair<string, chrono::steady_clock::time_point> gen_key();

private:
    // 队列存储 key 及其过期时间
    string preauthkey;
    chrono::steady_clock::time_point created_time;

    const chrono::minutes expire_duration = std::chrono::minutes(4);
};

#endif //HEADSCALE_MONITOR_KEY_MANAGER_H
