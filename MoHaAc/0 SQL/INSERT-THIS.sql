-- wx-anticheat Database Schema
-- Run this ONCE on your database

CREATE TABLE IF NOT EXISTS wx_anticheat (
  banID varchar(20) COLLATE utf8mb4_bin NOT NULL,
  playerName varchar(60) COLLATE utf8mb4_bin NOT NULL,
  steamid varchar(40) COLLATE utf8mb4_bin DEFAULT NULL,
  ip varchar(45) COLLATE utf8mb4_bin DEFAULT NULL,
  license varchar(100) COLLATE utf8mb4_bin DEFAULT NULL,
  discordid varchar(100) COLLATE utf8mb4_bin DEFAULT NULL,
  fivemid varchar(40) COLLATE utf8mb4_bin DEFAULT NULL,
  reason varchar(512) COLLATE utf8mb4_bin NOT NULL,
  HWID varchar(130) COLLATE utf8mb4_bin NOT NULL,
  HWID2 varchar(130) COLLATE utf8mb4_bin NOT NULL,
  HWID3 varchar(130) COLLATE utf8mb4_bin NOT NULL,
  HWID4 varchar(130) COLLATE utf8mb4_bin NOT NULL,
  HWID5 varchar(130) COLLATE utf8mb4_bin NOT NULL,
  bannedAt timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (banID),
  INDEX idx_steamid (steamid),
  INDEX idx_license (license),
  INDEX idx_discordid (discordid),
  INDEX idx_ip (ip),
  INDEX idx_hwid (HWID),
  INDEX idx_hwid2 (HWID2),
  INDEX idx_bannedAt (bannedAt)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_bin;
