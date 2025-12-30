/* -------------------------------------------------------------------------
 *  This file is part of the MindStudio project.
 * Copyright (c) 2025 Huawei Technologies Co.,Ltd.
 *
 * MindStudio is licensed under Mulan PSL v2.
 * You can use this software according to the terms and conditions of the Mulan PSL v2.
 * You may obtain a copy of Mulan PSL v2 at:
 *
 *          http://license.coscl.org.cn/MulanPSL2
 *
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
 * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
 * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 * See the Mulan PSL v2 for more details.
 * ------------------------------------------------------------------------- */


#include <gtest/gtest.h>
#include <dirent.h>
#include <cstdio>

using namespace std;

TEST(MakeInstall, make_install_file_output_expect_success) {
    /*
     *   !! Be Aware !!
     *   Any change to this UT or UT failure may introduce compile or functional fatal error.
     *   If not sure about compile deliverables, contact MDE & FO
     */
    string makeInstallPath = "../output";
    map<string, set<string>> fileCheckMap = {
        {"/", {"bin", "lib64"}},
        {"/bin", {"llvm-symbolizer", "msopprof", "kernel-launcher"}},
        {"/lib64", {"libmsopprof_injection.so", "libprofplugin_memorychart.so", "dfx_kernel_dav-c220.o",
                    "dfx_kernel_dav-m200.o", "dfx_kernel_dav-c220-cube.json", "dfx_kernel_dav-m200.json",
                    "libprofplugin_instrprofend.so", "libprofplugin_operandrecord.so",
                    "empty_kernel_dav-c220-vec.json", "empty_kernel_dav-c220-vec.o"}},
    };

    DIR* dir;
    struct dirent* ent;
    int fileFoundCount;

    for (auto & it : fileCheckMap) {
        dir = opendir((makeInstallPath + it.first).c_str());
        printf("%s: ", (makeInstallPath + it.first).c_str());
        ASSERT_NE(dir, nullptr);
        fileFoundCount = 0;
        while ((ent = readdir(dir)) != nullptr) {
            string entry_name = ent->d_name;
            if (entry_name == "__pycache__") {
                continue;
            }
            if (it.first == "/") {
                auto found = it.second.find(entry_name);
                if (found != it.second.end()) {
                    fileFoundCount += 1;
                }
            } else {
                if (entry_name != "." && entry_name != "..") {
                    printf("%s ", ent->d_name);
                    fileFoundCount += 1;
                }
            }
        }
        closedir(dir);
        printf("%d %lu\n", fileFoundCount, it.second.size());
        ASSERT_EQ(fileFoundCount, it.second.size());
    }
}