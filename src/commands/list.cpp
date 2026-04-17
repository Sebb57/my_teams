#include "commands/list.hpp"
#include "macros.h"

const std::string ListCommand::getName() const {
    return "list";
}

std::string ListCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated) return UNAUTHORIZED;

    auto &session = *ctx.clientSession;
    auto &store = *ctx.store;

    if (!session.threadUuid.empty()) {
        for (const auto &r : store.getRepliesByThread(session.threadUuid))
            session.send("200|REPLY|" + r.thread_uuid + "|" + r.author_uuid + "|" +
                std::to_string(r.created_at) + "|" + r.body);
        return END;
    }
    if (!session.channelUuid.empty()) {
        for (const auto &t : store.getThreadsByChannel(session.channelUuid))
            session.send("200|THREAD|" + t.uuid + "|" + t.creator_uuid + "|" +
                std::to_string(t.created_at) + "|" + t.title + "|" + t.body);
        return END;
    }
    if (!session.teamUuid.empty()) {
        for (const auto &c : store.getChannelsByTeam(session.teamUuid))
            session.send("200|CHANNEL|" + c.uuid + "|" + c.name + "|" + c.description);
        return END;
    }
    for (const auto &t : store.getAllTeams())
        session.send("200|TEAM|" + t.uuid + "|" + t.name + "|" + t.description);
    return END;
}

extern "C" ListCommand *getInstance() { return new ListCommand(); }