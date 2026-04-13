#include "commands/list.hpp"
#include "server/TeamRepo.hpp"
#include "server/ChannelRepo.hpp"
#include "server/ThreadRepo.hpp"
#include "server/ReplyRepo.hpp"
#include "macros.h"

const std::string ListCommand::getName() const {
    return "list";
}

std::string ListCommand::execute(
    const commandContext &ctx,
    const std::vector<std::string> &args
) {
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    auto &session = *ctx.clientSession;
    auto &conn    = *ctx.DBConnection;

    try {
        if (!session.threadUuid.empty()) {
            auto replies = ReplyRepo::findByThread(
                conn,
                session.threadUuid
            );
            
            for (const auto &r : replies)
                session.send("200|REPLY|" + r.thread_uuid + "|" +
                    r.author_uuid + "|" +
                    std::to_string(r.created_at) + "|" + r.body);
            return END;
        }

        if (!session.channelUuid.empty()) {
            auto threads = ThreadRepo::findByChannel(
                conn,
                session.channelUuid);

            for (const auto &t : threads)
                session.send("200|THREAD|" + t.uuid + "|" +
                    t.creator_uuid + "|" +
                    std::to_string(t.created_at) + "|" +
                    t.title + "|" + t.body);
            return END;
        }

        if (!session.teamUuid.empty()) {
            auto channels = ChannelRepo::findByTeam(
                conn,
                session.teamUuid
            );
            for (const auto &c : channels)
                session.send("200|CHANNEL|" + c.uuid + "|" +
                    c.name + "|" + c.description);
            return END;
        }

        auto teams = TeamRepo::findAll(conn);
        for (const auto &t : teams)
            session.send("200|TEAM|" + t.uuid + "|" +
                t.name + "|" + t.description);
        return END;

    } catch (const std::exception &) {
        return INTERNAL_ERROR;
    }
}

extern "C" ListCommand *getInstance() { return new ListCommand(); }