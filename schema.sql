
CREATE EXTENSION IF NOT EXISTS "uuid-ossp";

CREATE TABLE IF NOT EXISTS users (
    uuid        UUID        PRIMARY KEY DEFAULT uuid_generate_v4(),
    name        VARCHAR(32) NOT NULL UNIQUE,
    is_online   BOOLEAN     NOT NULL DEFAULT FALSE,
    created_at  BIGINT      NOT NULL DEFAULT EXTRACT(EPOCH FROM NOW())
);

CREATE TABLE IF NOT EXISTS teams (
    uuid         UUID         PRIMARY KEY DEFAULT uuid_generate_v4(),
    name         VARCHAR(32)  NOT NULL UNIQUE,
    description  VARCHAR(255) NOT NULL,
    creator_uuid UUID         NOT NULL REFERENCES users(uuid) ON DELETE SET NULL,
    created_at   BIGINT       NOT NULL DEFAULT EXTRACT(EPOCH FROM NOW())
);

CREATE TABLE IF NOT EXISTS subscriptions (
    user_uuid UUID NOT NULL REFERENCES users(uuid) ON DELETE CASCADE,
    team_uuid UUID NOT NULL REFERENCES teams(uuid) ON DELETE CASCADE,
    PRIMARY KEY (user_uuid, team_uuid)
);

CREATE TABLE IF NOT EXISTS channels (
    uuid         UUID         PRIMARY KEY DEFAULT uuid_generate_v4(),
    team_uuid    UUID         NOT NULL REFERENCES teams(uuid) ON DELETE CASCADE,
    name         VARCHAR(32)  NOT NULL,
    description  VARCHAR(255) NOT NULL,
    created_at   BIGINT       NOT NULL DEFAULT EXTRACT(EPOCH FROM NOW()),
    UNIQUE (team_uuid, name)
);

CREATE TABLE IF NOT EXISTS threads (
    uuid         UUID         PRIMARY KEY DEFAULT uuid_generate_v4(),
    channel_uuid UUID         NOT NULL REFERENCES channels(uuid) ON DELETE CASCADE,
    creator_uuid UUID         NOT NULL REFERENCES users(uuid) ON DELETE SET NULL,
    title        VARCHAR(32)  NOT NULL,
    body         VARCHAR(512) NOT NULL,
    created_at   BIGINT       NOT NULL DEFAULT EXTRACT(EPOCH FROM NOW()),
    UNIQUE (channel_uuid, title)
);

CREATE TABLE IF NOT EXISTS replies (
    uuid         UUID         PRIMARY KEY DEFAULT uuid_generate_v4(),
    thread_uuid  UUID         NOT NULL REFERENCES threads(uuid) ON DELETE CASCADE,
    author_uuid  UUID         NOT NULL REFERENCES users(uuid) ON DELETE SET NULL,
    body         VARCHAR(512) NOT NULL,
    created_at   BIGINT       NOT NULL DEFAULT EXTRACT(EPOCH FROM NOW())
);

CREATE TABLE IF NOT EXISTS private_messages (
    uuid          UUID         PRIMARY KEY DEFAULT uuid_generate_v4(),
    sender_uuid   UUID         NOT NULL REFERENCES users(uuid) ON DELETE SET NULL,
    receiver_uuid UUID         NOT NULL REFERENCES users(uuid) ON DELETE SET NULL,
    body          VARCHAR(512) NOT NULL,
    created_at    BIGINT       NOT NULL DEFAULT EXTRACT(EPOCH FROM NOW())
);

CREATE INDEX IF NOT EXISTS idx_channels_team        ON channels(team_uuid);
CREATE INDEX IF NOT EXISTS idx_threads_channel      ON threads(channel_uuid);
CREATE INDEX IF NOT EXISTS idx_replies_thread       ON replies(thread_uuid);
CREATE INDEX IF NOT EXISTS idx_pm_sender            ON private_messages(sender_uuid);
CREATE INDEX IF NOT EXISTS idx_pm_receiver          ON private_messages(receiver_uuid);
CREATE INDEX IF NOT EXISTS idx_subscriptions_user   ON subscriptions(user_uuid);
CREATE INDEX IF NOT EXISTS idx_subscriptions_team   ON subscriptions(team_uuid);