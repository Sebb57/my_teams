#include "commands/use.hpp"
#include "server/TeamRepo.hpp"
#include "server/ChannelRepo.hpp"
#include "server/ThreadRepo.hpp"
#include "server/utils.hpp"
#include "macros.h"

const std::string UseCommand::getName() const {
    return "use";
}

std::string UseCommand::execute(
    const commandContext &ctx,
    const std::vector<std::string> &args
) {
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    ctx.clientSession->teamUuid = "";
    ctx.clientSession->channelUuid = "";
    ctx.clientSession->threadUuid = "";

    try {
        if (args.empty() || args[0].empty())
            return OK;

        const std::string &teamUuid = args[0];
        if (!isValidUuid(teamUuid))
            return UNKNOWN_TEAM + teamUuid;
        if (!TeamRepo::findByUuid(*ctx.DBConnection, teamUuid))
            return UNKNOWN_TEAM + teamUuid;
        ctx.clientSession->teamUuid = teamUuid;

        if (args.size() < 2 || args[1].empty())
            return OK;

        const std::string &chanUuid = args[1];
        if (!isValidUuid(chanUuid))
            return UNKNOWN_CHANNEL + chanUuid;
        if (!ChannelRepo::findByUuid(*ctx.DBConnection, chanUuid))
            return UNKNOWN_CHANNEL + chanUuid;
        ctx.clientSession->channelUuid = chanUuid;

        if (args.size() < 3 || args[2].empty())
            return OK;

        const std::string &threadUuid = args[2];
        if (!isValidUuid(threadUuid))
            return UNKNOWN_THREAD + threadUuid;
        if (!ThreadRepo::findByUuid(*ctx.DBConnection, threadUuid))
            return UNKNOWN_THREAD + threadUuid;
        ctx.clientSession->threadUuid = threadUuid;

        return OK;

    } catch (const std::exception &) {
        return INTERNAL_ERROR;
    }
}

extern "C" UseCommand *getInstance() {
    return new UseCommand();
}