//
// Created by 1877365685 on 2025/9/28.
//

#include "key_manager.h"
#include <sstream>

key_manager::key_manager() {}

key_manager::~key_manager() {}

string key_manager::get_key() {

    auto now = chrono::steady_clock::now();

    // 判断 key 是否过期
    if (created_time <= now) {
        gen_key();

    return preauthkey;
}

pair<string, chrono::steady_clock::time_point> key_manager::gen_key() {
    // 使用sudo headscale preauthkeys create \
    //                        --user 1 \
    //                        --reusable \
    //                        --expiration 5m
    // 生成preauthkey，并存放到队列中

}
