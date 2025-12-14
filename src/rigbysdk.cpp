#include "rigbysdk/rigbysdk.hpp"

#include <curl/curl.h>

#include <sstream>

namespace rigbysdk {

namespace {
size_t write_callback(char* ptr, size_t size, size_t nmemb, void* userdata) {
    auto* stream = static_cast<std::string*>(userdata);
    size_t count = size * nmemb;
    stream->append(ptr, count);
    return count;
}
}  // namespace

RigbyClient::RigbyClient(std::string token, std::string base_url)
    : base_url_(std::move(base_url)), token_(std::move(token)) {}

std::string RigbyClient::call(const std::vector<std::string>& path, const std::string& data_json) const {
    if (path.empty()) {
        throw std::runtime_error("path is required");
    }

    std::string url = base_url_;
    if (!url.empty() && url.back() == '/') {
        url.pop_back();
    }
    url += "/";
    for (size_t i = 0; i < path.size(); ++i) {
        if (i > 0) url += "/";
        url += path[i];
    }

    std::string payload = R"({"json":)";
    payload += data_json.empty() ? "null" : data_json;
    payload += "}";

    CURL* curl = curl_easy_init();
    if (!curl) {
        throw std::runtime_error("failed to init curl");
    }

    struct curl_slist* headers = nullptr;
    std::string auth_header = "Authorization: Bearer " + token_;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, auth_header.c_str());

    std::string response_data;
    long response_code = 0;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
        throw std::runtime_error(curl_easy_strerror(res));
    }

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (response_code < 200 || response_code >= 300) {
        std::ostringstream oss;
        oss << "status " << response_code << ": " << response_data;
        throw std::runtime_error(oss.str());
    }

    return response_data;
}

std::string ConfigRoutes::get(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "config", "get"}, data_json);
}

std::string ConfigRoutes::update_chests(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "config", "updateChest"}, data_json);
}

std::string ConfigRoutes::update_security(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "config", "updateSecurity"}, data_json);
}

std::string ConfigRoutes::update_server(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "config", "updateServer"}, data_json);
}

std::string AnalyticsRoutes::overview(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "analytics", "overview"}, data_json);
}

std::string GauntletsRoutes::list(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "gauntlets", "list"}, data_json);
}

std::string GauntletsRoutes::create(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "gauntlets", "create"}, data_json);
}

std::string LevelsRoutes::search(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "levels", "search"}, data_json);
}

std::string LevelsRoutes::get(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "levels", "details"}, data_json);
}

std::string LevelsRoutes::update_metadata(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "levels", "updateMetadata"}, data_json);
}

std::string LevelsRoutes::update_music(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "levels", "updateMusic"}, data_json);
}

std::string LevelsRoutes::update_rating(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "levels", "updateRating"}, data_json);
}

std::string MapPacksRoutes::list(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "mappacks", "list"}, data_json);
}

std::string MapPacksRoutes::create(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "mappacks", "create"}, data_json);
}

std::string MasonLabRoutes::get(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "masonlab", "get"}, data_json);
}

std::string MasonLabRoutes::save(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "masonlab", "save"}, data_json);
}

std::string MusicRoutes::list(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "music", "list"}, data_json);
}

std::string MusicRoutes::create_from_newgrounds(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "music", "createFromNewgrounds"}, data_json);
}

std::string MusicRoutes::create_from_url(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "music", "createFromUrl"}, data_json);
}

std::string MusicRoutes::update_metadata(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "music", "updateMetadata"}, data_json);
}

std::string MusicRoutes::delete_all(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "music", "deleteAll"}, data_json);
}

std::string MusicRoutes::toggle_ban(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "music", "toggleBan"}, data_json);
}

std::string PlayerSongsRoutes::list(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "player", "songs", "list"}, data_json);
}

std::string PlayerSongsRoutes::create(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "player", "songs", "create"}, data_json);
}

std::string PlayerSongsRoutes::create_from_newgrounds(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "player", "songs", "createFromNewgrounds"}, data_json);
}

std::string PlayerSongsRoutes::create_from_url(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "player", "songs", "createFromUrl"}, data_json);
}

std::string PlayerRoutes::login(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "player", "login"}, data_json);
}

std::string PlayerRoutes::profile(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "player", "profile"}, data_json);
}

std::string PlayersRoutes::list(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "players", "list"}, data_json);
}

std::string PlayersRoutes::assign(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "players", "assign"}, data_json);
}

std::string PublicRoutes::page(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "public", "page"}, data_json);
}

std::string QuestsRoutes::list(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "quests", "list"}, data_json);
}

std::string QuestsRoutes::create(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "quests", "create"}, data_json);
}

std::string QuestsRoutes::remove(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "quests", "remove"}, data_json);
}

std::string RolesRoutes::list(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "roles", "list"}, data_json);
}

std::string RolesRoutes::create(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "roles", "create"}, data_json);
}

std::string RolesRoutes::update(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "roles", "update"}, data_json);
}

std::string RolesRoutes::remove(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "roles", "delete"}, data_json);
}

std::string ServerRoutes::list_members(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "listMembers"}, data_json);
}

std::string ServerRoutes::list_invites(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "listInvites"}, data_json);
}

std::string ServerRoutes::create_invite(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "createInvite"}, data_json);
}

std::string ServerRoutes::revoke_invite(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "revokeInvite"}, data_json);
}

std::string ServerRoutes::join(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "join"}, data_json);
}

std::string ServerRoutes::update_member(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "updateMember"}, data_json);
}

std::string ServerRoutes::remove_member(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "removeMember"}, data_json);
}

std::string ServerRoutes::leave(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "leave"}, data_json);
}

std::string ServerRoutes::list() const {
    return client_->call({"rpc", "gdps", "list"});
}

std::string ServerRoutes::mysrvs() const {
    return client_->call({"rpc", "gdps", "mysrvs"});
}

std::string ServerRoutes::createsrv(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "createsrv"}, data_json);
}

std::string ServerRoutes::deletesrv(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "deletesrv"}, data_json);
}

std::string ServerRoutes::getinfo(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "getinfo"}, data_json);
}

std::string ServerRoutes::toggle_public(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "togglePublic"}, data_json);
}

std::string ServerRoutes::submit_external(const std::string& data_json) const {
    return client_->call({"rpc", "gdps", "submitExternal"}, data_json);
}

std::string NotificationRoutes::list() const {
    return client_->call({"rpc", "notifications", "list"});
}

std::string NotificationRoutes::mark_as_read(const std::string& data_json) const {
    return client_->call({"rpc", "notifications", "markAsRead"}, data_json);
}

std::string NotificationRoutes::mark_all_as_read() const {
    return client_->call({"rpc", "notifications", "markAllAsRead"});
}

std::string NotificationRoutes::remove(const std::string& data_json) const {
    return client_->call({"rpc", "notifications", "delete"}, data_json);
}

std::string UserRoutes::me() const {
    return client_->call({"rpc", "user", "me"});
}

std::string UserRoutes::update_profile(const std::string& data_json) const {
    return client_->call({"rpc", "user", "updateProfile"}, data_json);
}

std::string UserRoutes::list_sessions() const {
    return client_->call({"rpc", "user", "listSessions"});
}

std::string UserRoutes::revoke_session(const std::string& data_json) const {
    return client_->call({"rpc", "user", "revokeSession"}, data_json);
}

std::string UserRoutes::revoke_all_sessions() const {
    return client_->call({"rpc", "user", "revokeAllSessions"});
}

std::string UserRoutes::delete_account() const {
    return client_->call({"rpc", "user", "deleteAccount"}, R"({"confirmation":"delete"})");
}

}  // namespace rigbysdk
