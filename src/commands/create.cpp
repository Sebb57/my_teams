#include "commands/create.hpp"
#include "server/TeamRepo.hpp"
#include "server/ChannelRepo.hpp"
#include "server/ThreadRepo.hpp"
#include "server/ReplyRepo.hpp"
#include "macros.h"

extern "C" {
    #include "logging_server.h"
}

const std::string CreateCommand::getName() const {
    return "create";
}

std::string CreateCommand::execute(
    const commandContext &ctx,
    const std::vector<std::string> &args
) {
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    auto &session = *ctx.clientSession;
    auto &conn    = *ctx.DBConnection;

    try {
        if (!session.threadUuid.empty()) {
            if (args.empty() || args[0].empty()) return BAD_REQUEST;

            if (!TeamRepo::isSubscribed(conn, session.userUuid, session.teamUuid))
                return UNAUTHORIZED;

            auto reply = ReplyRepo::create(conn, session.threadUuid,
                                           session.userUuid, args[0]);
            server_event_reply_created(session.threadUuid.c_str(),
                session.userUuid.c_str(),
                args[0].c_str());
            return "200|REPLY_CREATED|" + reply.thread_uuid + "|" +
                reply.author_uuid + "|" +
                std::to_string(reply.created_at) + "|" + reply.body;
        }

        if (!session.channelUuid.empty()) {
            if (args.size() < 2 || args[0].empty() || args[1].empty())
                return BAD_REQUEST;

            if (!TeamRepo::isSubscribed(
                conn,
                session.userUuid,
                session.teamUuid
            ))
                return UNAUTHORIZED;

            auto thread = ThreadRepo::create(
                conn,
                session.channelUuid,
                session.userUuid,
                args[0], args[1]
            );
            server_event_thread_created(
                session.channelUuid.c_str(),
                thread.uuid.c_str(),
                session.userUuid.c_str(),
                args[0].c_str(), args[1].c_str());
            return "200|THREAD_CREATED|" + thread.uuid + "|" +
                thread.creator_uuid + "|" +
                std::to_string(thread.created_at) + "|" +
                thread.title + "|" + thread.body;
        }
        if (!session.teamUuid.empty()) {
            if (args.size() < 2 || args[0].empty() || args[1].empty())
                return BAD_REQUEST;

            if (!TeamRepo::isSubscribed(
                conn,
                session.userUuid,
                session.teamUuid
            ))
                return UNAUTHORIZED;

            auto channel = ChannelRepo::create(
                conn,
                session.teamUuid,
                args[0],
                args[1])
            ;
            server_event_channel_created(
                session.teamUuid.c_str(),
                channel.uuid.c_str(),
                args[0].c_str()
            );
            return "200|CHANNEL_CREATED|" + channel.uuid + "|" +
                channel.name + "|" + channel.description;
        }

        if (args.size() < 2 || args[0].empty() || args[1].empty())
            return BAD_REQUEST;

        auto team = TeamRepo::create(
            conn,
            args[0],
            args[1],
            session.userUuid
        );
        server_event_team_created(
            team.uuid.c_str(), args[0].c_str(),
            session.userUuid.c_str()
        );
        return "200|TEAM_CREATED|" + team.uuid + "|" +
            team.name + "|" + team.description;

    } catch (const pqxx::unique_violation &) {
        return ALREADY_EXISTS;
    } catch (const std::exception &) {
        return INTERNAL_ERROR;
    }
}

extern "C" CreateCommand *getInstance() {
    return new CreateCommand();
}
