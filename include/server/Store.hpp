#ifndef STORE_HPP_
#define STORE_HPP_

#include <vector>
#include <string>
#include <optional>

struct User {
    std::string uuid;
    std::string name;
    bool is_online = false;
};

struct Team {
    std::string uuid;
    std::string name;
    std::string description;
    std::string creator_uuid;
};

struct Channel {
    std::string uuid;
    std::string team_uuid;
    std::string name;
    std::string description;
};

struct Thread {
    std::string uuid;
    std::string channel_uuid;
    std::string creator_uuid;
    std::string title;
    std::string body;
    long long created_at = 0;
};

struct Reply {
    std::string uuid;
    std::string thread_uuid;
    std::string author_uuid;
    std::string body;
    long long created_at = 0;
};

struct PrivateMessage {
    std::string uuid;
    std::string sender_uuid;
    std::string receiver_uuid;
    std::string body;
    long long created_at = 0;
};

struct Subscription {
    std::string user_uuid;
    std::string team_uuid;
};

class Store {
    public:

        static Store &get() {
            static Store s;
            return s;
        }

        static std::string generateUuid();

        User createUser(const std::string &name);
        std::optional<User> findUserByName(const std::string &name);
        std::optional<User> findUserByUuid(const std::string &uuid);
        std::vector<User>  getAllUsers();
        void setOnline(const std::string &uuid, bool online);
        void setAllOffline();

        Team createTeam(
            const std::string &name,
            const std::string &desc,
            const std::string &creatorUuid
        );
        std::optional<Team> findTeamByUuid(const std::string &uuid);
        std::optional<Team> findTeamByName(const std::string &name);
        std::vector<Team> getAllTeams();
        std::vector<Team> getTeamsByUser(const std::string &userUuid);

        void subscribe(const std::string &userUuid, const std::string &teamUuid);
        void unsubscribe(const std::string &userUuid, const std::string &teamUuid);
        bool isSubscribed(const std::string &userUuid, const std::string &teamUuid);
        std::vector<User> getSubscribers(const std::string &teamUuid);

        Channel createChannel(
            const std::string &teamUuid,
            const std::string &name,
            const std::string &desc
        );
        std::optional<Channel> findChannelByUuid(const std::string &uuid);
        std::vector<Channel> getChannelsByTeam(const std::string &teamUuid);

        Thread createThread(
            const std::string &channelUuid,
            const std::string &creatorUuid,
            const std::string &title,
            const std::string &body
        );
        std::optional<Thread> findThreadByUuid(const std::string &uuid);
        std::vector<Thread> getThreadsByChannel(const std::string &channelUuid);

        Reply createReply(
            const std::string &threadUuid,
            const std::string &authorUuid,
            const std::string &body
        );
        std::vector<Reply> getRepliesByThread(const std::string &threadUuid);

        PrivateMessage createMessage(
            const std::string &senderUuid,
            const std::string &receiverUuid,
            const std::string &body
        );
        std::vector<PrivateMessage> getConversation(const std::string &userA, const std::string &userB);

    private:
        Store() = default;

        std::vector<User> _users;
        std::vector<Team> _teams;
        std::vector<Subscription> _subscriptions;
        std::vector<Channel> _channels;
        std::vector<Thread> _threads;
        std::vector<Reply> _replies;
        std::vector<PrivateMessage> _messages;
};

#endif