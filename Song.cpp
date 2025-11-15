#include "Song.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>

namespace {
    std::string trim_copy(const std::string &s) {
        auto b = s.begin(), e = s.end();
        while (b != e && std::isspace(*b)) ++b;
        while (e != b && std::isspace(*(e - 1))) --e;
        return std::string(b, e);
    }
    std::string to_lower_copy(const std::string &s) {
        std::string r;
        r.reserve(s.size());
        for (unsigned char c : s) r.push_back(std::tolower(c));
        return r;
    }
    std::string join_tags(const std::vector<std::string> &tags) {
        std::string r;
        for (size_t i = 0; i < tags.size(); ++i) {
            if (i) r += ", ";
            r += tags[i];
        }
        return r;
    }
}

int Song::next_id_ = 1;

Song::Song(const std::string &title,
           const std::string &artist,
           int durationSec,
           int rating) {
    std::string cleanTitle = trim_copy(title);
    std::string cleanArtist = trim_copy(artist);
    if (cleanTitle.empty()) {
        std::cout << "[错误] 标题不能为空\n";
        return;
    }
    if (cleanArtist.empty()) {
        std::cout << "[错误] 艺人不能为空\n";
        return;
    }
    if (durationSec <= 0) {
        std::cout << "[错误] 时长必须为正整数（秒）\n";
        return;
    }
    if (rating < 1 || rating > 5) {
        std::cout << "[错误] 评分必须在 1...5 之间\n";
        return;
    }
    id_ = next_id_++;
    title_ = cleanTitle;
    artist_ = cleanArtist;
    duration_sec_ = durationSec;
    rating_ = rating;
    valid_ = true;
}

bool Song::set_title(const std::string &t) {
    std::string s = trim_copy(t);
    if (s.empty()) {
        std::cout << "[提示] 标题不能为空，已忽略本次修改\n";
        return false;
    }
    title_ = s;
    return true;
}

bool Song::set_artist(const std::string &a) {
    std::string s = trim_copy(a);
    if (s.empty()) {
        std::cout << "[提示] 艺人不能为空，已忽略本次修改\n";
        return false;
    }
    artist_ = s;
    return true;
}

bool Song::set_duration(int sec) {
    if (sec <= 0) {
        std::cout << "[提示] 时长需为正整数，已忽略本次修改\n";
        return false;
    }
    duration_sec_ = sec;
    return true;
}

bool Song::set_rating(int r) {
    if (r < 1 || r > 5) {
        std::cout << "[提示] 评分需在 1..5，已忽略本次修改\n";
        return false;
    }
    rating_ = r;
    return true;
}

bool Song::add_tag(const std::string &tag) {
    std::string t = trim_copy(tag);
    if (t.empty()) {
        std::cout << "[提示] 空标签已忽略\n";
        return false;
    }
    std::string low = to_lower_copy(t);
    for (const auto &ex : tags_)
        if (to_lower_copy(ex) == low) {
            std::cout << "[提示] 标签已存在（忽略大小写）\n";
            return false;
        }
    tags_.push_back(t);
    return true;
}

bool Song::remove_tag(const std::string &tag) {
    std::string low = to_lower_copy(trim_copy(tag));
    for (auto it = tags_.begin(); it != tags_.end(); ++it)
        if (to_lower_copy(*it) == low) {
            tags_.erase(it);
            return true;
        }
    std::cout << "[提示] 未找到该标签\n";
    return false;
}

bool Song::matches_keyword(const std::string &kw) const {
    std::string key = to_lower_copy(trim_copy(kw));
    if (key.empty()) return false;
    std::string t = to_lower_copy(title_);
    std::string a = to_lower_copy(artist_);
    if (t.find(key) != std::string::npos) return true;
    if (a.find(key) != std::string::npos) return true;
    for (const auto &tag : tags_)
        if (to_lower_copy(tag).find(key) != std::string::npos) return true;
    return false;
}

std::ostream &operator<<(std::ostream &os, const Song &s) {
    os << "[#" << s.id_ << "] " << s.artist_ << " - " << s.title_
       << " (" << s.duration_sec_ << "s) " << std::string(s.rating_, '*');
    if (!s.tags_.empty()) os << "  [tags: " << join_tags(s.tags_) << "]";
    return os;
}

bool operator<(const Song &a, const Song &b) {
    if (a.rating_ != b.rating_) return a.rating_ > b.rating_;
    if (a.title_ != b.title_) return a.title_ < b.title_;
    return a.id_ < b.id_;
}