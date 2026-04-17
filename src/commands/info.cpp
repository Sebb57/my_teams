#include "commands/info.hpp"
#include "macros.h"

const std::string InfoCommand::getName() const {
    return "info";
}

std::string InfoCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    auto &session = *ctx.clientSession;
    auto &store = *ctx.store;

    if (!session.threadUuid.empty()) {
        auto t = store.findThreadByUuid(session.threadUuid);
        if (!t)
            return UNKNOWN_THREAD + session.threadUuid;
        return "200|THREAD|" + t->uuid + "|" + t->creator_uuid + "|" +
            std::to_string(t->created_at) + "|" + t->title + "|" + t->body;
    }
    if (!session.channelUuid.empty()) {
        auto c = store.findChannelByUuid(session.channelUuid);
        if (!c)
            return UNKNOWN_CHANNEL + session.channelUuid;
        return "200|CHANNEL|" + c->uuid + "|" + c->name + "|" + c->description;
    }
    if (!session.teamUuid.empty()) {
        auto t = store.findTeamByUuid(session.teamUuid);
        if (!t)
            return UNKNOWN_TEAM + session.teamUuid;
        return "200|TEAM|" + t->uuid + "|" + t->name + "|" + t->description;
    }
    auto u = store.findUserByUuid(session.userUuid);
    if (!u)
        return INTERNAL_ERROR;
    return "200|USER|" + u->uuid + "|" + u->name + "|" + (u->is_online ? "1" : "0");
}

extern "C" InfoCommand *getInstance() { return new InfoCommand(); }