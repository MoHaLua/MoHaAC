MoHa = {}

-- PLEASE DO NOT LEAVE THIS CONFIG FILE AS IT IS!
-- EVERY SERVER IS NOT CONFIGURED THE SAME

-- ┌─┐┌┐┌┌┬┐┬┌─┐┬ ┬┌─┐┌─┐┌┬┐  ┌─┐┌─┐┌┬┐┌┬┐┬┌┐┌┌─┐┌─┐
-- ├─┤│││ │ ││  ├─┤├┤ ├─┤ │   └─┐├┤  │  │ │││││ ┬└─┐
-- ┴ ┴┘└┘ ┴ ┴└─┘┴ ┴└─┘┴ ┴ ┴   └─┘└─┘ ┴  ┴ ┴┘└┘└─┘└─┘

MoHa.Debug = false       -- Admins can be detected. Players are able to be detected more than once. Do NOT use in production
MoHa.Locale =
"en"                  -- Locale to use. Modify/Create locales in locales/ folder. Premade options - [en/cs]
MoHa.txAdminAuth = true -- Enable support for admin checking via txAdmin
MoHa.screenshotModule =
"screenshot-basic"    -- Change this if you renamed your sc-basic resource (Make sure it matches). Or keep disabled if you don't want to use screenshots
MoHa.banIDFormat = 2    -- 1 = ABCD-1234 (DEFAULT) | 2 = #1234 (NEW)
MoHa.autoSQL = false     -- Automatically inserts the SQL file for you if it's not in your database already
MoHa.punishType =
'BAN'                 -- (LOG/KICK/BAN) | LOG (Will only send the log) | KICK (Will only kick the player and send the log) | BAN (Will ban the player and send the log)


MoHa.HeartBeat = {    -- HeartBeat settings, leave as it is, unless something is not working!
    enabled = true, -- (RECOMMENDED TO TURN ON) Enable Heartbeat system, the anticheat will check if player is responding on the client, prevents stopping the anticheat
    maxTime = 30,   -- If the server doesn't receive any response from the client in X secs, disconnect him. Do not set it under 10 seconds
}

MoHa.AdminMenu = {
    enable = true,           -- Enable NUI admin menu for your registered admins (/moha)
    backgroundBlur = true,   -- Blur background when the admin menu is opened
    espSelf = true,          -- See yourself on ESP options
    espMaxDist = 350.0,      -- Maximum distance for ESP to draw
    screenshotTimeout = 3,   -- In seconds, maximum time the anticheat can try to take player's screenshot until giving up
    rgb = { 255, 255, 255 }, -- RGB values for color rendering
    permissionLevel = "all", -- [all/limited] - all = Every registered admin can open the panel | limited = Only set identifiers can open the panel (configure below)
    allowedIds = {           -- Identifiers that can open the admin panel (if permissionLevel is set to "limited` You can use any identifier type")
    },
    adminPin = "",           -- Optional: PIN required to open admin panel (leave empty to disable). Adds second factor beyond admin status.
    adminPinAttempts = 3     -- Max PIN attempts before temporary lockout
}

-- [[ HWID Spoofing Protection (Enterprise) ]]
MoHa.HWIDSpoofing = true           -- Detects HWID spoofing attempts across sessions
MoHa.HWIDBindToSession = true      -- Binds HWID to session token for verification
MoHa.HWIDCheckInterval = 60000     -- How often to re-verify HWID (ms)
MoHa.TokenRotationInterval = 300000 -- How often to rotate session tokens (ms)

-- [[ Client Performance Monitor ]]
MoHa.PerformanceMonitor = true     -- Monitor client performance metrics
MoHa.PerformanceMonitorInterval = 30000 -- How often to report (ms)

MoHa.ProtectedEvents = { -- List of events that will be protected using Safe Events. Refer to safeevents/USAGE.md or the docs
    ["test:event"] = true
}

MoHa.Framework = {
    framework = "qb", -- [standalone/esx/qb]   -- If you choose ESX you can edit the ESX import in editable/ folder

    -- If you set the framework to standalone, you don't need to edit the settings below, they won't have any effect

    -- [ Money Settings ]
    moneyCheck = true,             -- Regularly checks the player's money balance to see if the amount has changed by a large amount in short time
    moneyCheckType = "both",       -- [both/cash/bank] -- Which account to check for suspicious changes?
    moneyCheckInterval = 5,        -- [in seconds] How often to check for balance changes
    moneyCheckThreshold = 500000000, -- If player's balance rises over this value, player will get detected
}

MoHa.Prefix =
'Toke RP Anticheat'                                      -- You can rename the anticheat, this prefix will be in chat messages or when being punished
MoHa.showReason = true                                -- Should banned players be able to see the reason for being banned?
MoHa.appealDiscord = 'https://dsc.gg/tokerp'    -- Your Discord link (MUST BE A URL)
MoHa.pingOnDetect = true                              -- Set this to true if you want to enable discord @everyone pings on new detections
MoHa.chatMessages = false                              -- Set this to true if you want to send chat message on new detection including cheater's name and reason. (Everyone will see this message). Great for debugging
MoHa.OCR = true                                       -- On Screen Detection - Once in a while the script will take screenshot from every player and search it for any suspicious words (mod menus)
MoHa.OCRCheckInterval = 20000                      -- In ms, how often should the anticheat check player's screen? Lower values = Faster checks = Higher lag spikes. Recommended to keep at default value (15000)
MoHa.spoilerIP = true                                 -- Add IP addresses into spoiler tag in discord logs?
MoHa.maxUsernameLength = -1                           -- Maximum username length player can have. Set to -1 to disable
MoHa.needDiscord = true                              -- Player can(not) join with(out) discord identifier
MoHa.nameBlacklist = true                            -- Block blacklisted names on connection

MoHa.DetectionPunishments = {                         -- You can set different punish method for these detections.
    -- ["donttouch"] = "BAN/KICK/LOG"
    ["donttouch"] = "BAN",
    ["noclip"] = "BAN",                             -- No-Clip Detection (MoHa.antiNoClip)
    ["freecam"] = "BAN",                            -- Freecam Detection (MoHa.antiFreeCam)
    ["godmode"] = "BAN",                            -- GodMode Detection (MoHa.antiGodMode)
    ["fastrun"] = "BAN",                            -- FastRun Detection (MoHa.antiFastRun)
    ["teleport"] = "BAN",                           -- Teleport Detection (MoHa.antiTeleport)
    ["blips"] = "BAN",                              -- Blips Detection (MoHa.antiBlips)
    ["invisibility"] = "BAN",                       -- Invisibility Detection (MoHa.antiInvisible)
    ["hwid_spoofing"] = "BAN",                      -- HWID Spoofing Detection (MoHa.HWIDSpoofing)
}

MoHa.connectingCard = { -- If enabled, players will see "Connecting..." text while connecting. You can translate it in the locale file
    enabled = false,
    length = 3500     -- in ms, how long should the card be shown to connecting players
}

MoHa.whitelistedResources = { -- Starting/Stopping these resources will have no effect on resource start/stop detections.
    ['es_extended'] = true,
}

MoHa.EventLimiter = {
    -- Event Name    Maximum amount of times the event can be triggered in short time
    ["test:event"] = 5
}

-- ┌─┐┬  ┬┌─┐┌┐┌┌┬┐  ┌┬┐┌─┐┌┬┐┌─┐┌─┐┌┬┐┬┌─┐┌┐┌┌─┐
-- │  │  │├┤ │││ │    ││├┤  │ ├┤ │   │ ││ ││││└─┐
-- └─┘┴─┘┴└─┘┘└┘ ┴   ─┴┘└─┘ ┴ └─┘└─┘ ┴ ┴└─┘┘└┘└─┘

MoHa.antiNUIDevTools = true         -- Detects nui_devtools ingame
MoHa.antiResourceStop = true       -- Anti resource stop - If true, do NOT ensure resources on live server - it will ban everyone
MoHa.antiResourceStart = true      -- Anti resource start - If true, do NOT ensure resources on live server - it will ban everyone
MoHa.antiClearTasks = true          -- Detects kicking other players from cars etc.
MoHa.antiGiveWeapons = true        -- Detects giving weapons
MoHa.antiRemoveWeapons = true       -- Detects removing weapons
MoHa.antiModuleStop = true          -- Detects if cheater stops or modifies the state of the screenshot module
MoHa.messageBlacklist = true       -- Kicks player for blacklisted words in chat
MoHa.antiBlacklistPlate = true      -- Detects blacklisted vehicle plates (Blacklist is below)
MoHa.antiPlateChange = true        -- Detects if player changes his vehicle plate (Can cause problems with vehicle shops)
MoHa.antiFold = true                -- Detects fold player option (ex. in Skript.gg cheat)
MoHa.antiKill = true                -- Detects kill player option (ex. in Skript.gg cheat)
MoHa.antiObjectAttach = true        -- Deletes all objects that are attached to players
MoHa.antiFastRun = true             -- Detects fast run
MoHa.antiTeleport = true            -- Detects if player is far away from his last position (teleporting)
MoHa.antiOverlay = true            -- Detects Mouse UI overlays (like eulen)
MoHa.antiMagicBullet = true        -- Detects magic bullet cheats (Shooting through walls)
MoHa.antiBlacklistedWeapon = true   -- Detects if player has weapon on blacklist
MoHa.antiBlacklistedVehicles = true -- Detects if player is in blacklisted vehicle
MoHa.antiGodMode = true             -- Detects god mode
MoHa.antiNoClip = true              -- Detects players noclipping
MoHa.antiVehicleNoClip = true       -- Detects players noclipping in vehicles
MoHa.antiStatebagCrash = true       -- Detects cheaters trying to crash your server by overflowing statebags
MoHa.antiRapidFire = true           -- Detects abnormally fast shooting
MoHa.antiNoRecoil = true            -- Detects no weapon recoil
MoHa.antiTaze = true                -- Prevents cheaters from tazing other players
MoHa.antiInfiniteRoll = true        -- Detects infinite combat roll
MoHa.antiRadar = false              -- Detects if player has radar without being in any vehicle
MoHa.antiAIs = true                 -- Anti citizen AIs like No Recoil, Give all weapons, Boost Damage etc.
MoHa.antiMenus = true               -- Anti LUA Menus - This is significantly faster than OCR, because it only detects the most basic menus
MoHa.antiFreeCam = true             -- Anti FreeCam Hack
MoHa.antiSmallPed = true            -- Anti small/tiny ped
MoHa.antiInvisible = true          -- Anti Invisible Player
MoHa.antiSilentAim = true           -- Detects bigger hitboxes (x64a.rpf)
MoHa.antiVDM = false                -- Vehicles will do ZERO damage to players
MoHa.antiDamageBoost = true         -- Detects Citizen AIs and mods for boosted damage
MoHa.antiDefenseBoost = true        -- Detects Citizen AIs and mods for boosted defense
MoHa.antiInfiniteStamina = true     -- Detects infinite stamina mods/cheats/ais
MoHa.antiSuperJump = true           -- Detects Super Jump cheat
MoHa.antiBlips = false              -- Detects player blips cheat (See other players on map) - Disable if you're using any police blips script
MoHa.antiSpectate = true            -- Detects if player tries to spectate other players
MoHa.fakeTriggers = true            -- Fake triggers that will pop-up in mod menus and executors
MoHa.antiExplosiveAmmo = true       -- Detects explosive ammo
MoHa.antiInfiniteAmmo = true        -- Anti infinite ammo in clip
MoHa.antiThermal = true             -- Anti Thermal Vision (Has bypass for players in helicopters)
MoHa.antiNightVision = true         -- Anti Night Vision
MoHa.antiSpoofedShot = true         -- Detects spoofed bullets (shots the player didn't fired)
MoHa.antiAimbot = true              -- Detects suspiciously precise aiming on other players, might cause false detections.
MoHa.antiMachoMenus = true          -- Detects Macho-based cheat menus (Fodo, moon, wize) with 8 countermeasure layers

-- ╔═╗╔╦╗╦╔═╗╦╔╗╔╔═╗╔╦╗  ╔═╗╔═╗╦  ╦╔═╗╔╗╔╔═╗╔╦╗╦╔═╗╔╗╔╔═╗
-- ╚═╗ ║ ║║ ╦║║║║╚═╗ ║   ║ ╦╠═╣║  ║║╣ ║║║╠═╣ ║ ║║ ║║║║╚═╗
-- ╚═╝ ╩ ╩╚═╝╩╝╚╝╚═╝ ╩   ╚═╝╩ ╩╩═╝╩╚═╝╝╚╝╩ ╩ ╩ ╩╚═╝╝╚╝╚═╝

-- [[ FiveGuard-Level Authority System (Server-Side) ]]
MoHa.AuthorityNoclip = true         -- Server-authoritative noclip detection (validates movement server-side)
MoHa.AuthorityTeleport = true       -- Server-authoritative teleport detection with ping compensation
MoHa.AuthorityTeleportDistance = 250-- Minimum distance to trigger teleport detection
MoHa.AuthorityVehicleNoclip = true  -- Server-side vehicle noclip detection
MoHa.AuthorityHealth = true         -- Server-side health validation (catches godmode clientside bypass)
MoHa.AuthoritySpeed = true          -- Server-side speed validation
MoHa.AuthorityMaxRunSpeed = 35.0    -- Maximum allowed player run speed server-side

-- [[ Anti-Injection System ]]
MoHa.AntiDebugger = true            -- Detects Lua debuggers attached to the client
MoHa.AntiMemoryScan = true          -- Detects memory scanning tools (Cheat Engine, etc.)
MoHa.AntiPointerScan = true         -- Detects pointer scanning for value modification
MoHa.AntiResourceTamper = true      -- Detects tampering with the anticheat resource
MoHa.AntiNUIInject = true           -- Detects NUI injection attempts
MoHa.AntiWebsocketInject = true     -- Detects websocket injection
MoHa.AntiModelChange = true         -- Detects player model changes (ped swapping)
MoHa.AntiTrainerDetection = true    -- Detects common cheat trainers blocking natives
MoHa.AntiEntityInjection = true     -- Detects entity injection attacks
MoHa.ResourceScanning = true        -- Scans resources for malicious code patterns
MoHa.InjectionScanInterval = 120000 -- How often to scan (ms)
MoHa.IntegrityScanInterval = 30000  -- Client integrity check interval (ms)
MoHa.MemoryScanInterval = 60000     -- Memory scan interval (ms)

-- [[ Anti-VPN / Proxy System ]]
MoHa.AntiVPN = true                 -- Detects VPN/Proxy/TOR connections
MoHa.IPQualityAPIKey = ""           -- IPQualityScore API key for advanced VPN detection (leave empty to disable)

-- [[ Detection Sharing Network ]]
MoHa.DetectionSharing = true        -- Share detections across resources/network

-- [[ Enhanced Anti-Cheat Aimbot (AI-Level) ]]
MoHa.AntiAdvancedAimbot = true      -- Advanced aimbot detection (angle snapping, silent aim patterns)
MoHa.AntiTriggerBot = true          -- Detects triggerbot patterns (instant shots on target acquisition)
MoHa.AntiSpinBot = true             -- Detects spinbot/view angle manipulation
MoHa.AntiAntiAim = true             -- Detects anti-aim/desync cheats

-- [[ Damage Validation System ]]
MoHa.DamageValidation = true        -- Server-side bullet/damage validation
MoHa.AntiMagicBullet = true         -- Detects shooting through walls beyond weapon range
MoHa.AntiDamageBoostOverride = true -- Detects damage boost overrides server-side
MoHa.AntiInstantHit = true          -- Detects impossible fire rates (instant hit)
MoHa.AntiLongRangeAimbot = true     -- Detects abnormally accurate long-range shots

-- [[ Player Replay System ]]
MoHa.PlayerReplay = true            -- Records player movement for forensic analysis
MoHa.ReplayMaxFrames = 5000         -- Max frames to keep per player
MoHa.ReplayRetentionTime = 3600      -- Seconds to keep replay data (1 hour)
MoHa.ReplayKeepAfterDisconnect = false -- Keep replay data after player leaves
MoHa.ReplayAnomalyDetection = true  -- Detect movement anomalies from replay data
MoHa.ReplayMaxSpeed = 30.0          -- Max speed before flagging (m/s)
MoHa.ReplayAnomalyThreshold = 5     -- Anomalies before detection

-- [[ SQL Injection Protection ]]
MoHa.SQLInjectionProtection = true  -- Blocks SQL injection attempts via chat/events

-- [[ DLL Scanner & Process Detection ]]
MoHa.DLLScanner = true              -- Scans for known cheat DLLs
MoHa.DLLScanInterval = 60000        -- DLL scan interval (ms)
MoHa.ProcessScanner = true          -- Scans for cheat processes
MoHa.ProcessScanInterval = 120000   -- Process scan interval (ms)
MoHa.SandboxieDetection = true      -- Detects VM/sandbox environments
MoHa.MemoryCRC = true               -- CRC checks on game memory
MoHa.CRCCheckInterval = 90000       -- Memory CRC check interval (ms)
MoHa.AntiSpeedhack = true           -- Client-side speedhack detection

-- [[ Client Verification System ]]
MoHa.ClientVerification = true      -- Challenge-response protocol to verify client
MoHa.VerificationInterval = 30000   -- Challenge interval (ms)
MoHa.VerificationMaxFails = 3       -- Max failed verifications before ban

-- [[ Resource Integrity ]]
MoHa.ResourceIntegrityCheck = true  -- Verify resource files haven't been tampered
MoHa.IntegrityCheckInterval = 120000 -- Integrity check interval (ms)
MoHa.ExpectedCRCValues = {}         -- CRC values for integrity verification
MoHa.ExpectedResourceSize = 0       -- Expected resource file size
MoHa.AntiResourceUnloader = true    -- Detects attempts to unload the anticheat

-- [[ Enterprise Native Module Configuration ]]
MoHa.EnterpriseMode = true              -- Enable all enterprise features
MoHa.UseNativeModule = true             -- Use compiled C++ native module
MoHa.NativeIATHookDetection = true      -- Detect IAT hooks via native module
MoHa.NativeInlineHookDetection = true   -- Detect inline hooks via native module
MoHa.NativePEIntegrity = true           -- Verify PE integrity via native module
MoHa.NativeThreadScanning = true        -- Scan for injected threads
MoHa.NativeWindowEnumeration = true     -- Enumerate windows for cheat detection
MoHa.NativeVMDetection = true           -- Detect VM/sandbox environments

-- [[ Trust Score System ]]
MoHa.TrustScoreSystem = true        -- Player trust score (100 = clean, 0 = banned)
MoHa.TrustScoreBanThreshold = 20    -- Trust score threshold for auto-ban

-- [[ Advanced Network Protection ]]
MoHa.AntiEventFlood = true          -- Detects event flooding
MoHa.EventFloodThreshold = 50       -- Max events in window before detection
MoHa.EventFloodWindow = 5           -- Time window in seconds
MoHa.AntiTriggerSpoof = true        -- Detects spoofed trigger events
MoHa.MaxChatLength = 500            -- Max chat message length

-- [[ Anti-Exploit / Crash Protection ]]
MoHa.AntiEntityOverflow = true      -- Detects mass entity creation
MoHa.MaxEntitySpawnRate = 50        -- Max entities per 5 seconds
MoHa.MaxStateBagKeyLength = 512     -- Max statebag key length
MoHa.MaxStateBagRate = 100          -- Max statebag changes per second

-- [[ Vehicle Exploit Protection ]]
MoHa.AntiVehicleFly = true          -- Detects vehicle fly (extreme roll/pitch)
MoHa.AntiVehicleBoost = true        -- Detects impossible acceleration
MoHa.MaxVehicleAccel = 50.0         -- Max allowed acceleration (m/s^2)
MoHa.AntiVehicleTransform = true    -- Detects vehicle model changing
MoHa.AntiVehicleParachute = true    -- Detects parachute on non-aircraft
MoHa.AntiVehicleRocketBoost = true  -- Detects speed beyond max * 2.5
MoHa.AntiVehicleWater = true        -- Detects driving on water
MoHa.AntiVehicleWheelie = true      -- Detects wheelie/stoppie on cars

-- [[ Anti-Tamper System ]]
MoHa.PolyHeartbeat = true           -- Multi-channel heartbeat (4 channels)
MoHa.PolyHeartbeatInterval = 8000   -- Heartbeat interval (ms)
MoHa.PolyHeartbeatCheck = 15000     -- Server-side check interval (ms)
MoHa.AntiResourceScan = true        -- Detect resource scanning attempts
MoHa.AntiEventMonitor = true        -- Detect event monitoring tools
MoHa.AntiMenuKeybinds = true        -- Detect menu keybind patterns
MoHa.AntiWindowFocus = true         -- Detect alt-tab/window focus exploits
MoHa.AntiBlackout = true            -- Detect blackout screen exploit
MoHa.AntiWaterWalk = true           -- Detect walking on water
MoHa.AntiNoRagdoll = true           -- Prevent no-ragdoll mods

-- ┌─┐┌─┐┬─┐┬  ┬┌─┐┬─┐  ┌┬┐┌─┐┌┬┐┌─┐┌─┐┌┬┐┬┌─┐┌┐┌┌─┐
-- └─┐├┤ ├┬┘└┐┌┘├┤ ├┬┘   ││├┤  │ ├┤ │   │ ││ ││││└─┐
-- └─┘└─┘┴└─ └┘ └─┘┴└─  ─┴┘└─┘ ┴ └─┘└─┘ ┴ ┴└─┘┘└┘└─┘

MoHa.antiBlacklistedVehiclesSpawn = false -- Detects if player spawns blacklisted vehicle (make sure to test the log mode to prevent false bans! it counts enviromental vehicles that spawned around him (like blimp))
MoHa.antiSpamPed = false                  -- Detects mass spawning of peds
MoHa.antiSpamVehicle = false              -- Detects mass spawning of vehicles
MoHa.antiSpamObject = false               -- Detects mass spawning of objects
MoHa.antiParticles = false                -- Detection of blacklisted particles
MoHa.antiExplosion = true                -- Blacklisted explosions
MoHa.cancelOtherExplosions = false       -- If an explosion type isn't on blacklist, it will get cancelled
MoHa.ExplosionModifiers = {              -- Toggle each explosion modifiers that will be detected and blocked
    invisible = true,                  -- Explosions that are invisible
    inaudible = true,                  -- Explosions that you cannot hear
    dmgBoost = true                    -- Explosions that have boosted damage
}
MoHa.antiObjects = true                  -- Detects creation of blacklisted objects and props
MoHa.antiPeds = true                     -- Detects creation of blacklisted peds
MoHa.explosionLimit = true               -- If true, player can only create a set amount of explosions in a specified time below before getting detected

MoHa.maxExplosionsInterval = 10000       -- In miliseconds. Player will get detected if he creates X explosions in X miliseconds
MoHa.maxExplosions = 12                  -- Maximum explosions player can create in short time before getting detected
MoHa.maxVehicle = 6                      -- Maximum vehicles player can create in short time before getting detected
MoHa.maxObject = 5                       -- Maximum vehicles player can create in short time before getting detected
MoHa.maxPed = 4                          -- Maximum vehicles player can create in short time before getting detected

MoHa.freecamDistance = 40                -- How far the camera has to be from player to trigger freecam detection.
MoHa.maxCreatingSpeed = 80               -- Stops spawning vehicles with large speeds (eg. Ram Player option in mod menus)
MoHa.teleportDistance = 250              -- How far player needs to be from his last location in short time to be detected?
MoHa.maximumModifier = 1.12              -- FLOAT VALUE! (0.0) - Minimum allowed damage/defense modifier before getting detected
MoHa.whitelistedCoords = {               -- Player won't be detected at these coords for freecam, for example on character selection
    vector3(0, 0, 0)
}

-- ┬    ┌─┐  ┌─┐  ┌─┐  ┬  ┌┐┌  ┌─┐
-- │    │ │  │ ┬  │ ┬  │  │││  │ ┬
-- ┴─┘  └─┘  └─┘  └─┘  ┴  ┘└┘  └─┘
MoHa.connectPrints = true  -- Prints player connecting
MoHa.connectLogs = false    -- Logs players connecting
MoHa.disconnectLogs = false -- Logs player disconnecting
MoHa.ExplosionLogs = true  -- Logs explosions

-- ┌┐ ┬  ┌─┐┌─┐┬┌─┬  ┬┌─┐┌┬┐┌─┐   ┌┬┐┌─┐┌┐ ┬  ┌─┐┌─┐  ┌─┐┌┐┌┌┬┐  ┌─┐┌┬┐┬ ┬┌─┐┬─┐  ┬  ┬┌─┐┌┬┐┌─┐
-- ├┴┐│  ├─┤│  ├┴┐│  │└─┐ │ └─┐    │ ├─┤├┴┐│  ├┤ └─┐  ├─┤│││ ││  │ │ │ ├─┤├┤ ├┬┘  │  │└─┐ │ └─┐
-- └─┘┴─┘┴ ┴└─┘┴ ┴┴─┘┴└─┘ ┴ └─┘┘   ┴ ┴ ┴└─┘┴─┘└─┘└─┘  ┴ ┴┘└┘─┴┘  └─┘ ┴ ┴ ┴└─┘┴└─  ┴─┘┴└─┘ ┴ └─┘

-- If any of these words are found on player's screen with OCR, he will get detected
-- OCR scans only native strings, like menus, pause menu or 3D/2D text, NUI elements (like chat) won't apply
MoHa.OCRWords = {
    "FlexSkazaMenu", "SidMenu", "Lynx8",
    "LynxEvo", "Maestro Menu", "redEngine",
    "HamMafia", "HamHaxia", "Dopameme",
    "redMENU", "Desudo", "explode",
    "gamesense", "Anticheat", "Tapatio",
    "Malossi", "RedStonia", "Chocohax",
    "skin changer", "torque multiple", "override player speed",
    "colision proof", "explosion proof", "copy outfit",
    "play single particle", "infinite ammo", "rip server",
    "remove ammo", "remove all weapons", "V1s_u4l",
    "injected", "Explode Players", "Ram Player",
    "fallout", "godmode", "god mode",
    "modmenu", "esx money", "give armor",
    "aimbot", "trigger", "triggerbot",
    "Rapid Fire", "rage bot", "ragebot",
    "rapidfire", "freecam", "execute",
    "noclip", "ckgangisontop", "lumia1",
    "ISMMENU", "TAJNEMENUMenu", "rootMenu",
    "Outcasts666", "WaveCheat", "NacroxMenu",
    "MarketMenu", "topMenu", "Flip Vehicle",
    "Rainbow Paintjob", "Combat Assiters", "Damage Multiplier",
    "Give All Weapons", "Teleport To Impact", "Explosive Impact",
    "Server Nuke Options", "No Ragdoll", "Super Powers",
    "invisible all vehicles", "Spam Message", "Destroy Map",
    "Delete Props", "Cobra Menu",
    "no-clip", "injected", "Money Options",
    "Nuke Options", "Aimbot", "TriggerBot",
    "RapidFire", "Force Player Blips", "Force Radar",
    "Force Gamertags", "Steal Outfit", "ESX Money Options",
    "press AV PAG", "TP to Waypoint", "Self Options",
    "Vehicle options", "Weapon Options", "spam Vehicles",
    "taze All", "explosive ammo", "super damage",
    "rapid fire", "Super Jump", "Infinite Roll",
    "Cage Player", "Give all", "No Criticals",
    "Move On Water", "Disable Ragdoll", "CutzuSD",
    "Vertisso", "fuck server", "lynx",
    "Teleport to Closest Vehicle", "CKGang", "CK Gang",
    "CKGang 2.0", "Toggle ESP",
    "NoClip", "No-Clip", "Semi-GodMode",
    "Repair Vehicle", "Fix Vehicle", "absolute",
    "Lumia", "Gamesense", "Fivesense",
    "SkidMenu", "Dopamine", "Explode",
    "Teleport Options", "infnite combat roll", "Hydro Menu",
    "Enter Menu Open Key", "Give Single Weapon", "Airstrike Player",
    "Taze Player", "Razer Menu", "Swagamine",
    "Visual Options", "d0pamine", "Infinite Stamina",
    "Blackout", "Delete Vehicles Within Radius", "Engine Power Boost",
    "Teleport Into Player's Vehicle", "menu keybind",
    "nospread", "transparent props", "bullet tracers",
    "Dumper", "LUA Executor", "Executor",
    "Lux Menu", "NEVERWHERE", "Event Blocker",
    "Spectate", "Wallhack", "triggers",
    "crosshair", "Alokas66", "Hacking System!",
    "Destroy Menu", "Server IP", "Teleport To"
}

-- [ Blacklisted Weapons ]
MoHa.Weapons = {
    --  TRANSLATION/LABEL    INGAME MODEL NAME
    ['Heavy Sniper'] = 'weapon_heavysniper',
    ['Sniper Rifle'] = "weapon_sniperrifle",
    ['Minigun'] = "weapon_minigun",
    ['Heavy Rifle'] = "weapon_heavyrifle",
    ['Heavy Sniper MK2'] = "weapon_heavysniper_mk2",
    ['Marksman Rifle'] = "weapon_marksmanrifle",
    ['Marksman Rifle MK2'] = "weapon_marksmanrifle_mk2",
    ['RPG'] = "weapon_rpg",
    ['Grenade Launcher'] = "weapon_granadelauncher",
    ['Navy Revolver'] = "weapon_navyrevolver",
    ['Double Action Revolver'] = "weapon_doubleaction",
    ['Flare Gun'] = "weapon_flaregun",
    ['Vintage Pistol'] = "weapon_vintagepistol",
    -- ['Taser'] = "weapon_stungun",
    ['Marksman Pistol'] = "weapon_marksmanpistol",
    ['Gadget Pistol'] = "weapon_gadgetpistol",
    -- ['Pistol MK2'] = "weapon_pistol_mk2",
    ['Bottle'] = "weapon_bottle",
    ['Stone Hatchet'] = "weapon_stone_hatchet",
    ['Flare'] = "weapon_flare",
    ['Snowball'] = "weapon_snowball",
    -- ['Gas Canister'] = "weapon_petrolcan",
    ['Parachute'] = "gadget_parachute",
    ['Hazard Canister'] = "weapon_hazardcan",
    ['Fertilizer Can'] = "weapon_fertilizercan",
    ['EMP Launcher'] = "weapon_emplauncher",
    ['Machine Gun'] = "weapon_mg",
    -- ['SNS Pistol'] = "weapon_snspistol",
    ['SNS Pistol MK2'] = "weapon_snspistol_mk2",
    -- ['Nightstick'] = "weapon_nightstick",
    ['Ray Pistol'] = "weapon_raypistol",
    ['Ray Carbine'] = "weapon_raycarbine",
    ['Combat MG'] = "weapon_combatmg",
    ['Combat MG MK2'] = "weapon_combatmg_mk2",
    ['SMG MK2'] = "weapon_smg_mk2",
    ['Revolver MK2'] = "weapon_revolver_mk2",
    ['RPG 2'] = "weapon_rpg_2",
    ['Smoke Launcher'] = "weapon_grenadelauncher_smoke",
    ['Firework Launcher'] = "weapon_firework",
    ['Railgun'] = "weapon_railgun",
    ['Homing Launcher'] = "weapon_hominglauncher",
    ['Compact Launcher'] = "weapon_compactlauncher",
    ['Ray Minigun'] = "weapon_rayminigun",
    ['Grenade'] = "weapon_grenade",
    ['BZ Gas'] = "weapon_bzgas",
    ['Molotov'] = "weapon_molotov",
    ['Sticky Bomb'] = "weapon_stickybomb",
    ['Pipe Bomb'] = "weapon_pipebomb",
    ['Proximity Mine'] = "weapon_proxmine"
}

MoHa.detectedKeys = { -- Controls (keys) that will be registered with the antiCheatOverlay
    121,            -- INSERT
}

-- [ Blacklists (I recommend you to read through it and edit it) ]
MoHa.Plates = { -- Blacklisted vehicle plates
    'nigger',
    'nigga',
    'faggot',
    'retard',
    'ownage',
    'owned',
    'ckgang',
    'skriptgg',
    'eulen',
    'fatality'
}

MoHa.TaskList = { -- Blacklisted tasks https://alloc8or.re/gta5/doc/enums/eTaskTypeIndex.txt
    100,
    101,
    151,
    221,
    222
}

MoHa.clipSize = { -- How many bullets should be allowed in certain weapons?
    -- [WEAPON] = MAX_BULLETS
    [`WEAPON_PISTOL`] = 18,
    [`WEAPON_CARBINERIFLE_MK2`] = 60,
    [`WEAPON_ASSAULTRIFLE`] = 60,
}


-- [ Blacklisted Particles ]
MoHa.Particles = {
    [`scr_firework_xmas_burst_rgw`] = true,
    [`exp_grd_petrol_pump`] = true,
    [`scr_clown_bul`] = true,
    [`scr_mich4_firework_trailburst_spawn`] = true,
    [`blood_shark_attack`] = true,
    [`td_blood_shotgun`] = true,
    [`td_blood_throat`] = true,
    [`blood_melee_punch`] = true,
    [`blood_exit`] = true,
    [`blood_chopper`] = true,
    [`trail_splash_blood`] = true,
    [`td_blood_stab`] = true,
    [`blood_armour_heavy`] = true,
    [`blood_mist`] = true,
    [`blood_nose`] = true,
    [`blood_entry_head_sniper`] = true,
    [`scr_ba_bomb_destroy`] = true,
    [`scr_clown_appears`] = true
}


-- [ Blacklisted/Fake Triggers ]
MoHa.triggerList = {
    -- type = 'client' = TriggerEvent
    -- type = 'server' = TriggerServerEvent

    -- ["esx_ambulancejob:revive"] = { type = "client" },

    ["esx:spawnVehicle"] = { type = "client" },
    ["esx:setgroup"] = { type = "client" },

    ["esx_garbagejob:payout"] = { type = "server" },
    ["esx_pizzajob:payout"] = { type = "server" },
    ["esx_truckerjob:payout"] = { type = "server" },
    ["AdminMenu:giveCash"] = { type = "server" },
    ["bank:deposit"] = { type = "server" },
    ["bank:withdraw"] = { type = "server" },
    ["esx_carthief:pay"] = { type = "server" },
    ["esx_gopostaljob:pay"] = { type = "server" },
    ["esx-qalle-jail:jailPlayer"] = { type = "server" },
    ["NB:recruterplayer"] = { type = "server" },
    ["paramedic:revive"] = { type = "server" },
    ["esx_jobs:caution"] = { type = "server" },
}


-- [ Blacklisted Names ]
MoHa.badNames = {
    "nigga",
    "nigger",
    "n1gger",
    "n1gg3r",
    "admin",
    "moderator",
    "owner",
    "coowner",
    "faggot",
    "kys",
    "retard",
    --[[ PREVENTS XSS INJECTION ]] "<script",
    --[[ PREVENTS XSS INJECTION ]] "<script src",
    --[[ PREVENTS XSS INJECTION ]] "<script src=",
    --[[ PREVENTS XSS INJECTION ]] "<script src =",
    --[[ PREVENTS XSS INJECTION ]] "<src =",
    --[[ PREVENTS XSS INJECTION ]] "<script>",
    --[[ PREVENTS XSS INJECTION ]] "/>",
    "moderator",
    "eulencheats",
    "eulen",
    'redengine',
    'susano',
    "lynxmenu",
    "atgmenu",
    "hacker",
    "rustchance.com",
    "rustchance",
    "hellcase.com",
    "hellcase",
    "youtube.com",
    "youtu.be",
    "youtube",
    "twitch.tv",
    "twitch",
    "chocohax",
    "https",
    "http",
    "www.",
    "?",
    "§",
    "pornhub.com",
    "porn",
    "pornhub",
}

-- [ Blacklisted chat messages ]
MoHa.blockedWords = {
    'negre',
    'negr',
    'nigga',
    'nigger',
    'niggers',
    'i hate niggers',
    'nate higgers',
    'retard',
    'faggots',
    'faggot',
    'kys'
}

-- [ Blacklisted Vehicles ]
MoHa.vehicleBlacklist = {
    ["oppressor"] = true,
    ["oppressor2"] = true,
    ["hydra"] = true,
    ["lazer"] = true,
    ["rhino"] = true,
    ["valkyrie"] = true,
    ["apc"] = true,
    ["barracks"] = true,
    ["minitank"] = true,
    ["barrage"] = true,
    ["chernobog"] = true,
    ["halftrack"] = true,
    ["khanjali"] = true,
    ["scarab"] = true,
    ["scarab2"] = true,
    ["scarab3"] = true,
    ["deluxo"] = true,
    ["thruster"] = true,
    ["trailersmall2"] = true,
    ["deathbike2"] = true,
    ["deathbike3"] = true,
    ["shotaro"] = true,
    ["dominator4"] = true,
    ["dominator5"] = true,
    ["dominator6"] = true,
    ["slamtruck"] = true,
}

-- [ Blacklisted Peds Models to spawn/use ]
MoHa.pedBlacklist = {
    [`a_c_dolphin`] = true,
    [`a_c_killerwhale`] = true,
    [`a_c_sharktiger`] = true,
    [`a_c_humpback`] = true,
    [`mp_m_niko_01`] = true,
    [`s_m_y_swat_01`] = true,
    [`u_m_y_pogo_01`] = true,
    [`player_one`] = true,
    [`player_two`] = true,
    [`u_m_m_jesus_01`] = true,
    [`u_m_y_babyd`] = true,
    [`u_m_y_zombie_01`] = true,
    [`u_m_y_pogo_0`] = true,
    [`s_m_y_clown_01`] = true,
    [`mp_f_cocaine_01`] = true,
    [`a_c_chimp`] = true,
    [`u_m_y_juggernaut_01`] = true
}


-- [ Blacklisted objects ]
MoHa.objectBlacklist = {
    "prop_doghouse_01", -- Trap player from susano.re
    "prop_ld_ferris_wheel",
    "ap1_lod_slod4",
    "cs4_lod_01_slod3",
    "p_spinning_anus_s",
    "sr_prop_stunt_tube_crn_15d_05a",
    "as_prop_as_dwslope30",
    "prop_carjack",
    "p_amb_brolly_01",
    "stt_prop_stunt_track_uturn",
    "stt_prop_stunt_track_turnice",
    "stt_prop_stunt_track_hill",
    "prop_gold_cont_01",
    "p_cablecar_s",
    "stt_prop_stunt_tube_l",
    "stt_prop_stunt_track_dwuturn",
    "prop_fnclink_05crnr1",
    "xs_prop_hamburgher_wl",
    "xs_prop_plastic_bottle_wl",
    "prop_windmill_01",
    "p_spinning_anus_s",
    "stt_prop_ramp_adj_flip_m",
    "stt_prop_ramp_adj_flip_mb",
    "stt_prop_ramp_adj_flip_s",
    "stt_prop_ramp_adj_flip_sb",
    "stt_prop_ramp_adj_hloop",
    "stt_prop_ramp_adj_loop",
    "stt_prop_ramp_jump_l",
    "stt_prop_ramp_jump_m",
    "stt_prop_ramp_jump_s",
    "stt_prop_ramp_jump_xl",
    "stt_prop_ramp_jump_xs",
    "stt_prop_ramp_jump_xxl",
    "stt_prop_ramp_multi_loop_rb",
    "stt_prop_ramp_spiral_l",
    "stt_prop_ramp_spiral_l_l",
    "stt_prop_ramp_spiral_l_m",
    "stt_prop_ramp_spiral_l_s",
    "stt_prop_ramp_spiral_l_xxl",
    "stt_prop_ramp_spiral_m",
    "stt_prop_ramp_spiral_s",
    "stt_prop_ramp_spiral_xxl",
    "stt_prop_stunt_track_dwslope30",
    "stt_prop_stunt_track_start",
    "stt_prop_stunt_track_slope45",
    "stt_prop_stunt_track_slope30",
    "stt_prop_stunt_track_slope15",
    "stt_prop_stunt_track_short",
    "stt_prop_stunt_track_sh45_a",
    "stt_prop_stunt_track_sh45",
    "stt_prop_stunt_track_sh30",
    "stt_prop_stunt_track_sh15",
    "stt_prop_stunt_track_otake",
    "stt_prop_stunt_track_link",
    "stt_prop_stunt_track_jump",
    "stt_prop_stunt_track_hill2",
    "stt_prop_stunt_track_hill",
    "stt_prop_stunt_track_funnel",
    "stt_prop_stunt_track_funlng",
    "stt_prop_stunt_track_fork",
    "stt_prop_stunt_track_exshort",
    "stt_prop_stunt_track_dwuturn",
    "stt_prop_stunt_track_dwturn",
    "stt_prop_stunt_track_dwslope45",
    "stt_prop_stunt_track_dwslope30",
    "stt_prop_stunt_track_dwslope15",
    "stt_prop_stunt_track_dwshort",
    "stt_prop_stunt_track_dwsh15",
    "stt_prop_stunt_track_dwlink_02",
    "stt_prop_stunt_track_dwlink",
    "stt_prop_stunt_track_cutout",
    "stt_prop_stunt_track_bumps",
    "stt_prop_stunt_target_small",
    "stt_prop_stunt_target",
    "stt_prop_stunt_soccer_sball",
    "stt_prop_stunt_soccer_lball",
    "stt_prop_stunt_soccer_goal",
    "stt_prop_stunt_soccer_ball",
    "stt_prop_stunt_ramp",
    "stt_prop_stunt_landing_zone_01",
    "stt_prop_stunt_jump_sb",
    "stt_prop_stunt_jump_s",
    "stt_prop_stunt_jump_mb",
    "stt_prop_stunt_jump_m",
    "stt_prop_stunt_jump_loop",
    "stt_prop_stunt_jump_lb",
    "stt_prop_stunt_jump_l",
    "stt_prop_stunt_jump45",
    "stt_prop_stunt_jump30",
    "stt_prop_stunt_jump15",
    "stt_prop_stunt_track_start",
    "prop_container_01a",
    "prop_contnr_pile_01a",
    "ce_xr_ctr2",
    "stt_prop_ramp_jump_xxl",
    "hei_prop_carrier_jet",
    "prop_parking_hut_2",
    "csx_seabed_rock3_",
    "db_apart_03_",
    "db_apart_09_",
    "stt_prop_stunt_tube_l",
    "stt_prop_stunt_track_dwuturn",
    "xs_prop_hamburgher_wl",
    "sr_prop_spec_tube_xxs_01a",
    "prop_air_bigradar",
    "p_tram_crash_s",
    "prop_windmill_01",
    "prop_start_gate_01",
    "prop_trailer_01_new",
    "sr_prop_sr_track_block_01",
    "sr_prop_spec_tube_xxs_04a",
    "stt_prop_stunt_soccer_sball",
    "stt_prop_stunt_track_cutout",
    "stt_prop_stunt_target_small",
    "prop_cj_big_boat",
    "stt_prop_stunt_domino"
}

MoHa.whitelistedObjects = { -- Whitelisted objects that won't be deleted by MoHa.antiObjectAttach, Anti Spam Objects and other detections. By default it contains all objects from scully_emotemenu.

    -- Prop Animations

    [`prop_pencil_01`] = true,
    [`prop_suitcase_01c`] = true,
    [`prop_tool_fireaxe`] = true,
    [`prop_tool_pickaxe`] = true,
    [`p_michael_backpack_s`] = true,
    [`prop_bskball_01`] = true,
    [`prop_fish_slice_01`] = true,
    [`prop_beach_ring_01`] = true,
    [`v_ret_ml_beerdus`] = true,
    [`v_ret_ml_beeram`] = true,
    [`v_ret_ml_beerpride`] = true,
    [`v_ret_ml_beerbar`] = true,
    [`prop_amb_beer_bottle`] = true,
    [`prop_beggers_sign_03`] = true,
    [`prop_beggers_sign_01`] = true,
    [`prop_beggers_sign_02`] = true,
    [`prop_beggers_sign_04`] = true,
    [`prop_binoc_01`] = true,
    [`hei_heist_sh_bong_01`] = true,
    [`xm3_prop_xm3_bong_01a`] = true,
    [`prop_bongos_01`] = true,
    [`prop_novel_01`] = true,
    [`prop_boombox_01`] = true,
    [`prop_cs_sol_glasses`] = true,
    [`prop_snow_flower_02`] = true,
    [`hei_prop_heist_box`] = true,
    [`prop_ld_case_01`] = true,
    [`prop_tool_broom`] = true,
    [`prop_pap_camera_01`] = true,
    [`prop_v_cam_01`] = true,
    [`bzzz_pizzahut_cup_a`] = true,
    [`prop_food_bs_bag_01`] = true,
    [`prop_food_cb_bag_01`] = true,
    [`prop_food_bag1`] = true,
    [`bzzz_pizzahut_menu_a`] = true,
    [`prop_pizza_box_02`] = true,
    [`bzzz_pizzahut_box_a`] = true,
    [`bkr_prop_biker_case_shut`] = true,
    [`prop_cash_case_01`] = true,
    [`prop_cash_case_02`] = true,
    [`ch_prop_ch_security_case_01a`] = true,
    [`v_ret_ml_beerben1`] = true,
    [`v_ret_ml_beerbla1`] = true,
    [`v_ret_ml_beerjak1`] = true,
    [`v_ret_ml_beerlog1`] = true,
    [`v_ret_ml_beerpis1`] = true,
    [`prop_beer_box_01`] = true,
    [`prop_mp_cone_02`] = true,
    [`ba_prop_battle_champ_open`] = true,
    [`vw_prop_vw_tray_01a`] = true,
    [`prop_amb_ciggy_01`] = true,
    [`prop_cigar_02`] = true,
    [`prop_cigar_01`] = true,
    [`prop_sponge_01`] = true,
    [`p_amb_clipboard_01`] = true,
    [`prop_roadcone02b`] = true,
    [`prop_parking_wand_01`] = true,
    [`prop_cs_bowie_knife`] = true,
    [`prop_tool_shovel`] = true,
    [`w_am_digiscanner`] = true,
    [`bkr_prop_duffel_bag_01a`] = true,
    [`prop_fishing_rod_01`] = true,
    [`prop_champ_flute`] = true,
    [`prop_food_bs_tray_03`] = true,
    [`prop_food_bs_tray_02`] = true,
    [`prop_food_cb_tray_02`] = true,
    [`prop_food_tray_02`] = true,
    [`prop_food_tray_03`] = true,
    [`bzzz_prop_torch_fire001`] = true,
    [`w_am_jerrycan`] = true,
    [`prop_controller_01`] = true,
    [`prop_cs_street_binbag_01`] = true,
    [`prop_bin_08open`] = true,
    [`prop_cs_bin_01`] = true,
    [`prop_cs_bin_03`] = true,
    [`prop_bin_08a`] = true,
    [`prop_bin_07d`] = true,
    [`bzzz_prop_gift_purple`] = true,
    [`bzzz_prop_gift_orange`] = true,
    [`bzzz_prop_gift_jewel`] = true,
    [`bzzz_prop_gift_bonbonier`] = true,
    [`prop_golf_wood_01`] = true,
    [`prop_acc_guitar_01`] = true,
    [`prop_el_guitar_01`] = true,
    [`prop_el_guitar_02`] = true,
    [`prop_el_guitar_03`] = true,
    [`sf_prop_sf_guitar_case_01a`] = true,
    [`vw_prop_casino_art_guitar_01a`] = true,
    [`sf_prop_sf_el_guitar_02a`] = true,
    [`prop_gun_case_01`] = true,
    [`ind_prop_firework_01`] = true,
    [`prop_mr_raspberry_01`] = true,
    [`pprp_icefishing_box_02`] = true,
    [`pprp_icefishing_box_01`] = true,
    [`prop_franklin_dl`] = true,
    [`prop_fib_badge`] = true,
    [`p_ld_id_card_002`] = true,
    [`prop_michael_sec_id`] = true,
    [`prop_lspd_badge`] = true,
    [`bkr_prop_fakeid_singledriverl`] = true,
    [`bkr_prop_fakeid_openpassport`] = true,
    [`prop_cs_dildo_01`] = true,
    [`p_cs_joint_02`] = true,
    [`prop_skid_chair_02`] = true,
    [`prop_leaf_blower_01`] = true,
    [`prop_phone_ing`] = true,
    [`prop_anim_cash_pile_01`] = true,
    [`prop_tourist_map_01`] = true,
    [`xm_prop_x17_bag_med_01a`] = true,
    [`prop_megaphone_01`] = true,
    [`prop_cs_mop_s`] = true,
    [`prop_police_id_board`] = true,
    [`bzzz_murder_axe001`] = true,
    [`w_pi_heavypistol`] = true,
    [`bzzz_murder_machete001`] = true,
    [`prop_v_bmike_01`] = true,
    [`p_ing_microphonel_01`] = true,
    [`prop_cliff_paper`] = true,
    [`ng_proc_paper_news_quik`] = true,
    [`ng_proc_paper_news_rag`] = true,
    [`prop_notepad_01`] = true,
    [`prop_cs_walking_stick`] = true,
    [`prideflag1`] = true,
    [`prideflag2`] = true,
    [`prideflag3`] = true,
    [`prideflag4`] = true,
    [`prideflag5`] = true,
    [`prideflag6`] = true,
    [`prideflag7`] = true,
    [`prideflag8`] = true,
    [`prideflag9`] = true,

    -- Food Animations (Consumable)
    [`sf_prop_sf_apple_01b`] = true,
    [`h4_prop_h4_caviar_tin_01a`] = true,
    [`prop_cs_bowl_01`] = true,
    [`prop_beerdusche`] = true,
    [`prop_beer_logopen`] = true,
    [`prop_beer_amopen`] = true,
    [`prop_beer_pissh`] = true,
    [`prop_cs_beer_bot_02`] = true,
    [`prop_bottle_brandy`] = true,
    [`prop_food_bs_coffee`] = true,
    [`prop_food_bs_juice01`] = true,
    [`prop_food_bs_chips`] = true,
    [`scully_boba`] = true,
    [`scully_boba2`] = true,
    [`scully_boba3`] = true,
    [`prop_candy_pqs`] = true,
    [`bzzz_food_xmas_lollipop_a`] = true,
    [`bzzz_food_xmas_lollipop_b`] = true,
    [`bzzz_food_xmas_lollipop_c`] = true,
    [`bzzz_food_xmas_lollipop_d`] = true,
    [`bzzz_food_xmas_lollipop_e`] = true,
    [`prop_drink_champ`] = true,
    [`v_ret_ml_chips2`] = true,
    [`p_amb_coffeecup_01`] = true,
    [`bzzz_foodpack_croissant001`] = true,
    [`prop_plastic_cup_02`] = true,
    [`prop_amb_donut`] = true,
    [`prop_donut_02`] = true,
    [`bzzz_foodpack_donut002`] = true,
    [`bzzz_foodpack_donut001`] = true,
    [`prop_ld_flow_bottle`] = true,
    [`prop_cs_burger_01`] = true,
    [`prop_ecola_can`] = true,
    [`prop_choc_ego`] = true,
    [`bzzz_animal_fish002`] = true,
    [`bzzz_food_xmas_gingerbread_a`] = true,
    [`prop_cs_hotdog_01`] = true,
    [`prop_cs_hotdog_02`] = true,
    [`bzzz_icecream_cherry`] = true,
    [`bzzz_icecream_chocolate`] = true,
    [`bzzz_icecream_lemon`] = true,
    [`bzzz_icecream_pistachio`] = true,
    [`bzzz_icecream_raspberry`] = true,
    [`bzzz_icecream_stracciatella`] = true,
    [`bzzz_icecream_strawberry`] = true,
    [`bzzz_icecream_walnut`] = true,
    [`natty_lollipop_spiral01`] = true,
    [`natty_lollipop_spiral02`] = true,
    [`natty_lollipop_spiral03`] = true,
    [`natty_lollipop_spiral04`] = true,
    [`natty_lollipop_spiral05`] = true,
    [`natty_lollipop_spiral06`] = true,
    [`natty_lollipop_spin01`] = true,
    [`natty_lollipop_spin02`] = true,
    [`natty_lollipop_spin03`] = true,
    [`natty_lollipop_spin04`] = true,
    [`natty_lollipop_spin05`] = true,
    [`natty_lollipop01`] = true,
    [`bzzz_food_xmas_macaroon_a`] = true,
    [`bzzz_food_dessert_a`] = true,
    [`v_res_tt_milk`] = true,
    [`scully_pho`] = true,
    [`prop_pineapple`] = true,
    [`v_res_tt_pizzaplate`] = true,
    [`prop_wine_rose`] = true,
    [`prop_rum_bottle`] = true,
    [`prop_sandwich_01`] = true,
    [`v_res_tt_can03`] = true,
    [`prop_taco_01`] = true,
    [`prop_tequila_bottle`] = true,
    [`prop_food_bs_burger2`] = true,
    [`prop_vodka_bottle`] = true,
    [`prop_wheat_grass_glass`] = true,
    [`prop_wheat_grass_half`] = true,
    [`prop_cs_whiskey_bottle`] = true,
    [`prop_wine_white`] = true,
    [`bzzz_food_xmas_mug_a`] = true,
    [`bzzz_food_xmas_mug_b`] = true,
    [`bzzz_food_xmas_mulled_wine_a`] = true,
}

-- [ Explosion Blacklist ] (https://wiki.rage.mp/index.php?title=Explosions)
MoHa.explosionList = {
    [0]  = "GRENADE",
    [1]  = "GRENADELAUNCHER",
    [2]  = "STICKYBOMB",
    [3]  = "MOLOTOV",
    [4]  = "ROCKET",
    [5]  = "TANKSHELL",
    [6]  = "HI_OCTANE",
    -- [7]  = "CAR",
    -- [8]  = "PLANE",
    -- [9]  = "PETROL_PUMP",
    -- [10] = "BIKE",
    -- [11] = "DIR_STEAM",
    -- [12] = "DIR_FLAME",
    -- [13] = "DIR_WATER_HYDRANT",
    -- [14] = "DIR_GAS_CANISTER",
    -- [15] = "BOAT",
    -- [16] = "SHIP_DESTROY",
    -- [17] = "TRUCK",
    -- [18] = "BULLET",
    [19] = "SMOKEGRENADELAUNCHER",
    [20] = "SMOKEGRENADE",
    [21] = "BZGAS",
    [22] = "FLARE",
    -- [23] = "GAS_CANISTER",
    -- [24] = "EXTINGUISHER",
    [25] = "PROGRAMMABLEAR",
    -- [26] = "TRAIN",
    -- [27] = "BARREL",
    -- [28] = "PROPANE",
    -- [29] = "BLIMP",
    -- [30] = "DIR_FLAME_EXPLODE",
    -- [31] = "TANKER",
    -- [32] = "PLANE_ROCKET",
    -- [33] = "VEHICLE_BULLET",
    -- [34] = "GAS_TANK",
    -- [35] = "BIRD_CRAP",
    [36] = "RAILGUN",
    -- [37] = "BLIMP2",
    [38] = "FIREWORK",
    -- [39] = "SNOWBALL",
    [40] = "PROXMINE",
    [41] = "VALKYRIE_CANNON",
    [42] = "AIR_DEFENSE",
    [43] = "PIPEBOMB",
    [44] = "VEHICLEMINE",
    [45] = "EXPLOSIVEAMMO",
    [46] = "APCSHELL",
    [47] = "BOMB_CLUSTER",
    [48] = "BOMB_GAS",
    [49] = "BOMB_INCENDIARY",
    [50] = "BOMB_STANDARD",
    [51] = "TORPEDO",
    [52] = "TORPEDO_UNDERWATER",
    [53] = "BOMBUSHKA_CANNON",
    [54] = "BOMB_CLUSTER_SECONDARY",
    [55] = "HUNTER_BARRAGE",
    [56] = "HUNTER_CANNON",
    [57] = "ROGUE_CANNON",
    [58] = "MINE_UNDERWATER",
    [59] = "ORBITAL_CANNON",
    [60] = "BOMB_STANDARD_WIDE",
    [61] = "EXPLOSIVEAMMO_SHOTGUN",
    [62] = "OPPRESSOR2_CANNON",
    [63] = "MORTAR_KINETIC",
    [64] = "VEHICLEMINE_KINETIC",
    [65] = "VEHICLEMINE_EMP",
    [66] = "VEHICLEMINE_SPIKE",
    [67] = "VEHICLEMINE_SLICK",
    [68] = "VEHICLEMINE_TAR",
    [69] = "SCRIPT_DRONE",
    [70] = "RAYGUN",
    [71] = "BURIEDMINE",
    [72] = "SCRIPT_MISSILE",
    [73] = "SCRIPT_MISSILE",
    [82] = "EXP_TAG_SUBMARINE_BIG"
}
