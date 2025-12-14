#pragma once

#include <stdexcept>
#include <string>
#include <vector>

namespace rigbysdk {

class RigbyClient {
public:
    explicit RigbyClient(std::string token, std::string base_url = "https://api.rigby.host");
    std::string call(const std::vector<std::string>& path, const std::string& data_json = "null") const;

private:
    std::string base_url_;
    std::string token_;
};

class ConfigRoutes {
public:
    explicit ConfigRoutes(const RigbyClient* client) : client_(client) {}
    std::string get(const std::string& data_json) const;
    std::string update_chests(const std::string& data_json) const;
    std::string update_security(const std::string& data_json) const;
    std::string update_server(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class AnalyticsRoutes {
public:
    explicit AnalyticsRoutes(const RigbyClient* client) : client_(client) {}
    std::string overview(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class GauntletsRoutes {
public:
    explicit GauntletsRoutes(const RigbyClient* client) : client_(client) {}
    std::string list(const std::string& data_json) const;
    std::string create(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class LevelsRoutes {
public:
    explicit LevelsRoutes(const RigbyClient* client) : client_(client) {}
    std::string search(const std::string& data_json) const;
    std::string get(const std::string& data_json) const;
    std::string update_metadata(const std::string& data_json) const;
    std::string update_music(const std::string& data_json) const;
    std::string update_rating(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class MapPacksRoutes {
public:
    explicit MapPacksRoutes(const RigbyClient* client) : client_(client) {}
    std::string list(const std::string& data_json) const;
    std::string create(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class MasonLabRoutes {
public:
    explicit MasonLabRoutes(const RigbyClient* client) : client_(client) {}
    std::string get(const std::string& data_json) const;
    std::string save(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class MusicRoutes {
public:
    explicit MusicRoutes(const RigbyClient* client) : client_(client) {}
    std::string list(const std::string& data_json) const;
    std::string create_from_newgrounds(const std::string& data_json) const;
    std::string create_from_url(const std::string& data_json) const;
    std::string update_metadata(const std::string& data_json) const;
    std::string delete_all(const std::string& data_json) const;
    std::string toggle_ban(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class PlayerSongsRoutes {
public:
    explicit PlayerSongsRoutes(const RigbyClient* client) : client_(client) {}
    std::string list(const std::string& data_json) const;
    std::string create(const std::string& data_json) const;
    std::string create_from_newgrounds(const std::string& data_json) const;
    std::string create_from_url(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class PlayerRoutes {
public:
    explicit PlayerRoutes(const RigbyClient* client)
        : client_(client), songs(client) {}

    std::string login(const std::string& data_json) const;
    std::string profile(const std::string& data_json) const;

    PlayerSongsRoutes songs;

private:
    const RigbyClient* client_;
};

class PlayersRoutes {
public:
    explicit PlayersRoutes(const RigbyClient* client) : client_(client) {}
    std::string list(const std::string& data_json) const;
    std::string assign(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class PublicRoutes {
public:
    explicit PublicRoutes(const RigbyClient* client) : client_(client) {}
    std::string page(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class QuestsRoutes {
public:
    explicit QuestsRoutes(const RigbyClient* client) : client_(client) {}
    std::string list(const std::string& data_json) const;
    std::string create(const std::string& data_json) const;
    std::string remove(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class RolesRoutes {
public:
    explicit RolesRoutes(const RigbyClient* client) : client_(client) {}
    std::string list(const std::string& data_json) const;
    std::string create(const std::string& data_json) const;
    std::string update(const std::string& data_json) const;
    std::string remove(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class ServerRoutes {
public:
    explicit ServerRoutes(const RigbyClient* client) : client_(client) {}

    std::string list_members(const std::string& data_json) const;
    std::string list_invites(const std::string& data_json) const;
    std::string create_invite(const std::string& data_json) const;
    std::string revoke_invite(const std::string& data_json) const;
    std::string join(const std::string& data_json) const;
    std::string update_member(const std::string& data_json) const;
    std::string remove_member(const std::string& data_json) const;
    std::string leave(const std::string& data_json) const;
    std::string list() const;
    std::string mysrvs() const;
    std::string createsrv(const std::string& data_json) const;
    std::string deletesrv(const std::string& data_json) const;
    std::string getinfo(const std::string& data_json) const;
    std::string toggle_public(const std::string& data_json) const;
    std::string submit_external(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class NotificationRoutes {
public:
    explicit NotificationRoutes(const RigbyClient* client) : client_(client) {}
    std::string list() const;
    std::string mark_as_read(const std::string& data_json) const;
    std::string mark_all_as_read() const;
    std::string remove(const std::string& data_json) const;

private:
    const RigbyClient* client_;
};

class UserRoutes {
public:
    explicit UserRoutes(const RigbyClient* client) : client_(client) {}
    std::string me() const;
    std::string update_profile(const std::string& data_json) const;
    std::string list_sessions() const;
    std::string revoke_session(const std::string& data_json) const;
    std::string revoke_all_sessions() const;
    std::string delete_account() const;

private:
    const RigbyClient* client_;
};

class GDPSRoutes {
public:
    explicit GDPSRoutes(const RigbyClient* client)
        : config(client),
          analytics(client),
          gauntlets(client),
          levels(client),
          mappacks(client),
          masonlab(client),
          music(client),
          player(client),
          players(client),
          public_(client),
          quests(client),
          roles(client),
          server(client) {}

    ConfigRoutes config;
    AnalyticsRoutes analytics;
    GauntletsRoutes gauntlets;
    LevelsRoutes levels;
    MapPacksRoutes mappacks;
    MasonLabRoutes masonlab;
    MusicRoutes music;
    PlayerRoutes player;
    PlayersRoutes players;
    PublicRoutes public_;
    QuestsRoutes quests;
    RolesRoutes roles;
    ServerRoutes server;
};

class RigbySDK {
public:
    explicit RigbySDK(std::string token, std::string base_url = "https://api.rigby.host")
        : client(std::move(token), std::move(base_url)),
          gdps(&client),
          notifications(&client),
          user(&client) {}

    RigbyClient client;
    GDPSRoutes gdps;
    NotificationRoutes notifications;
    UserRoutes user;
};

}  // namespace rigbysdk
