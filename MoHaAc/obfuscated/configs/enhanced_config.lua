-- Enhanced Configuration - Merged into MoHa namespace automatically
-- This extends the base MoHa config with enterprise-grade features
-- All values here will be merged into the MoHa table at runtime

if not MoHa then MoHa = {} end
if not MoHa.Enhanced then MoHa.Enhanced = {} end

MoHa.Enhanced.General = {
    Enabled = true,
    Debug = false,
    LogLevel = 2,
    DetectionCooldown = 15000,
    BanOnCritical = true,
    MaxWarningsBeforeBan = 5,
    TrackHistory = true,
    HistoryRetentionDays = 30,
    EnterpriseMode = true,
    UseNativeModule = true,
    NativeModulePath = "MoHaAntiCheatEnterprise.dll",
}

MoHa.Enhanced.Behavioral = {
    Enabled = true,
    AnalysisInterval = 10000,
    TrustScoreDecay = 0.95,
    AnomalyThreshold = 3.0,
    CollectData = true,
    TrackMovement = true,
    TrackCombat = true,
    TrackEconomy = true,
    TrackInteraction = true,

    SuspiciousPatterns = {
        InstantReaction = true, WallHacking = true, SpeedHacking = true,
        AimAssistance = true, FarmDetection = true, TransactionAnomaly = true,
    },

    Scoring = {
        InitialTrust = 100, MinTrust = 0, MaxTrust = 100,
        BanThreshold = 20, WarningThreshold = 50,
        DecayInterval = 300000, DecayAmount = 1,
    },

    AnomalyWeights = {
        Speed = 10, Teleport = 20, Aimbot = 25, Godmode = 30,
        Noclip = 25, WeaponHack = 20, EconFarming = 5, SuspiciousKills = 15,
    }
}

MoHa.Enhanced.SessionBinding = {
    Enabled = true, HWIDBinding = true, SessionTokenRotation = true,
    TokenRotationInterval = 300000, HeartbeatInterval = 10000,
    MaxMissedHeartbeats = 3, BindOnJoin = true,
    TrustScoreEnabled = true, TrustScoreThreshold = 40,
    MultiSessionDetection = true, CrossSessionVerification = true,
}

MoHa.Enhanced.AntiTamper = {
    Enabled = true, HeartbeatInterval = 5000, HeartbeatJitter = 2000,
    MaxMissedHeartbeats = 3, ChallengeInterval = 30000,
    ChallengeTimeout = 5000, ChallengeDifficulty = 3,
    PolyHeartbeat = { Enabled = true, Channels = 4, Interval = 7000, Jitter = 1500 },
    IntegrityCheck = { Enabled = true, CheckResources = true, CheckHashes = true, Interval = 60000 },
    ProcessProtection = { Enabled = true, AntiDebugger = true, AntiInjector = true, AntiHook = true, AntiMemoryWrite = true },
}

MoHa.Enhanced.Scanner = {
    Enabled = true, MemoryScanInterval = 45000, ProcessScanInterval = 60000, DLLScanInterval = 30000,
    MemoryRegions = { ScanHeap = true, ScanStack = true, ScanCode = true, ScanModule = true },
    SuspiciousPatterns = { NopSleds = true, JumpHooks = true, DetourPatterns = true, CodeCaves = true },
    ProcessBlacklist = {
        'cheatengine-x86_64.exe', 'cheatengine-x64.exe', 'x64dbg.exe', 'x32dbg.exe',
        'ollydbg.exe', 'ida64.exe', 'ida.exe', 'processhacker.exe',
        'extremeinjector.exe', 'sinjector.exe', 'winject.exe', 'injector.exe',
        'httpanalyzer.exe', 'fiddler.exe', 'wpepro.exe', 'wireshark.exe',
        'httpproxy.exe', 'dnschef.exe', 'burpsuite.exe', 'cheatengine.exe',
        'reclass.exe', 'immunitydebugger.exe', 'windbg.exe', 'x96dbg.exe',
        'reshade64.dll', 'reshade32.dll', 'd3d11.dll', 'd3d12.dll',
        'dxgi.dll', 'opengl32.dll',
    },
    ModuleBlacklist = {
        'xinput1_3.dll', 'xinput9_1_0.dll', 'd3d9.dll', 'version.dll',
        'winmm.dll', 'ws2_32.dll', 'cudart64_80.dll', 'cudart64_90.dll',
        'cudart64_100.dll', 'cudart64_110.dll',
    }
}

MoHa.Enhanced.Verification = {
    Enabled = true, ChallengeInterval = 25000, ChallengeJitter = 10000,
    MaxFailures = 3, Timeout = 4000, Complexity = 2,
    RequireHWID = true, RequireToken = true, TokenRotationInterval = 60000,
}

MoHa.Enhanced.DetectionNetwork = {
    Enabled = false, ShareDetections = false, ShareHWID = true, ShareIP = false,
    MasterServer = '', SyncInterval = 300000,
    AutoBanFromNetwork = false, NetworkBanThreshold = 3,
}

MoHa.Enhanced.Combat = {
    Enabled = true, TrackAccuracy = true, TrackKillDistance = true,
    TrackHeadshotRatio = true, TrackWeaponUsage = true, TrackReactionTime = true,
    AimbotDetection = {
        Enabled = true, SnapDetection = true, SmoothAimDetection = true,
        LockOnDetection = true, SilentAimDetection = true, AimAssistDetection = true,
        SnapThreshold = 0.5, SmoothThreshold = 1.5, LockOnDuration = 3000, SampleSize = 30,
    },
    Triggerbot = { Enabled = true, ReactionThreshold = 50, AccuracyThreshold = 95.0, ConsecutiveThreshold = 5 },
    Spinbot = { Enabled = true, HeadingChangeThreshold = 180, TimeWindow = 100, ConsecutiveDetections = 3 },
    DamageValidation = {
        Enabled = true, MaxDamagePerHit = 200, MaxHeadshotDamage = 150,
        MaxMeleeDamage = 100, ValidateWeaponRange = true, ValidateHitDetection = true,
    }
}

MoHa.Enhanced.Movement = {
    Enabled = true, AnalyzePattern = true, TrackPathHistory = true,
    PathHistoryLength = 100, CheckInterval = 5000,
    Anomalies = {
        Speed = { Enabled = true, Threshold = 3.5, Unit = 'sigma' },
        Acceleration = { Enabled = true, MaxAccel = 50.0 },
        JumpHeight = { Enabled = true, MaxHeight = 7.0 },
        AirControl = { Enabled = true, MaxControl = 0.5 },
    },
}

MoHa.Enhanced.Network = {
    Enabled = true, EventFloodThreshold = 60, EventFloodWindow = 10,
    TriggerSpoofDetection = true, MaxEventsPerSecond = 30, MaxChatMessagesPerSecond = 3,
    BlacklistedEventPatterns = {
        'esx:give', 'esx:set', 'esx:spawn', 'admin:', 'AdminMenu:',
        'bank:', '99kr', 'esx_society:', 'esx_jobs:', 'NB:', 'js:', 'ems:',
    },
    RateLimits = { Chat = 3, Weapon = 10, Vehicle = 5, Explosion = 5, Teleport = 1, Money = 5 },
}

MoHa.Enhanced.Admin = {
    MenuEnabled = true, LiveViewEnabled = true, AdvancedLogging = true,
    EvidenceAutoCapture = true, ScreenshotOnDetect = true, ReplayOnDetect = true,
    AutoWarnEnabled = true, ReportWebhookEnabled = true,
    DetectionStatsEnabled = true, PlayerHistoryEnabled = true,
}

exports('GetEnhancedConfig', function()
    return MoHa.Enhanced
end)
