#include "commands/info.hpp"
#include "server/UserRepo.hpp"
#include "server/TeamRepo.hpp"
#include "server/ChannelRepo.hpp"
#include "server/ThreadRepo.hpp"
#include "macros.h"

const std::string InfoCommand::getName() const {
    return "info";
}

std::string InfoCommand::execute(
    const commandContext &ctx,
    const std::vector<std::string> &args
) {
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    auto &session = *ctx.clientSession;
    auto &conn    = *ctx.DBConnection;

    try {
        if (!session.threadUuid.empty()) {
            auto thread = ThreadRepo::findByUuid(conn, session.threadUuid);
            
            if (!thread)
                return UNKNOWN_THREAD + session.threadUuid;
            return "200|THREAD|" + thread->uuid + "|" +
                thread->creator_uuid + "|" +
                std::to_string(thread->created_at) + "|" +
                thread->title + "|" + thread->body;
        }

        if (!session.channelUuid.empty()) {
            auto channel = ChannelRepo::findByUuid(conn, session.channelUuid);
            
            if (!channel)
                return UNKNOWN_CHANNEL + session.channelUuid;
            return "200|CHANNEL|" + channel->uuid + "|" +
                channel->name + "|" + channel->description;
        }

        if (!session.teamUuid.empty()) {
            auto team = TeamRepo::findByUuid(conn, session.teamUuid);
            
            if (!team)
                return UNKNOWN_TEAM + session.teamUuid;
            return "200|TEAM|" + team->uuid + "|" +
                team->name + "|" + team->description;
        }

        auto user = UserRepo::findByUuid(conn, session.userUuid);
        if (!user)
            return INTERNAL_ERROR;
        return "200|USER|" + user->uuid + "|" + user->name + "|" +
            (user->is_online ? "online" : "offline");

    } catch (const std::exception &) {
        return INTERNAL_ERROR;
    }
}

extern "C" InfoCommand *getInstance() { return new InfoCommand(); }