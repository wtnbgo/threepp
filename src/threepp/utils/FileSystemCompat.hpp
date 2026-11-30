#pragma once
// std::filesystem の «操作» 関数 (exists / absolute / create_directories) の代用。
// 一部の家庭用ゲーム機の標準ライブラリは std::filesystem::path だけを持ち、操作関数を
// 提供しない。その環境 (THREEPP_NO_FS_OPS、CMake のコンパイル試験で判定) では
// ifstream で開けるかどうかで存在を確かめ、絶対パス化はせず元のパスを返す。

#include <filesystem>
#include <fstream>
#include <system_error>

namespace threepp::utils {

    /// ファイルがあるか (THREEPP_NO_FS_OPS では読めるファイルだけ true。ディレクトリは false)
    inline bool fileExists(const std::filesystem::path& p) {
#ifdef THREEPP_NO_FS_OPS
        std::ifstream f(p, std::ios::binary);
        return f.good();
#else
        return std::filesystem::exists(p);
#endif
    }

    /// 表示用の絶対パス (THREEPP_NO_FS_OPS では元のパスのまま)
    inline std::filesystem::path absolutePath(const std::filesystem::path& p) {
#ifdef THREEPP_NO_FS_OPS
        return p;
#else
        return std::filesystem::absolute(p);
#endif
    }

    /// ディレクトリを作る (THREEPP_NO_FS_OPS では何もせず ec に失敗を入れる)
    inline bool createDirectories(const std::filesystem::path& p, std::error_code& ec) {
#ifdef THREEPP_NO_FS_OPS
        (void) p;
        ec = std::make_error_code(std::errc::function_not_supported);
        return false;
#else
        return std::filesystem::create_directories(p, ec);
#endif
    }

}// namespace threepp::utils
