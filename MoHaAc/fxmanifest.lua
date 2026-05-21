fx_version 'cerulean'
game 'gta5'
lua54 'yes'

description 'MoHa Anticheat - Advanced FiveM Protection'
author 'MoHa | v7.0'
version '7.0.0'

native 'MOHA_GET_HWID_DEEP'
native 'MOHA_GET_HWID_COMPONENTS'
native 'MOHA_SCAN_PROCESSES'
native 'MOHA_CHECK_DEBUGGER'
native 'MOHA_SCAN_MEMORY_SIGNATURES'
native 'MOHA_COUNT_SUSPICIOUS_THREADS'
native 'MOHA_GET_FILE_CRC'
native 'MOHA_GET_SHA1_HASH'
native 'MOHA_IS_MODULE_LOADED'
native 'MOHA_PROTECT_PROCESS'
native 'MOHA_CHECK_IAT_HOOK'
native 'MOHA_CHECK_INLINE_HOOK'
native 'MOHA_VERIFY_PE_INTEGRITY'
native 'MOHA_CHECK_VM'
native 'MOHA_CHECK_WINDOW_TITLE'
native 'MOHA_ENUMERATE_WINDOWS'
native 'MOHA_SCAN_MEMORY_REGION'
native 'MOHA_HIDE_THREAD'
native 'MOHA_PROTECT_MEMORY_REGION'
native 'MOHA_GET_SYSTEM_FIRMWARE_TABLE'
native 'MOHA_ENUMERATE_DRIVERS'
native 'MOHA_CHECK_SECURE_BOOT'
native 'MOHA_GET_TPM_ATTESTATION'
native 'MOHA_QUERY_ETW_SESSION'
native 'MOHA_MONITOR_HANDLE'
native 'MOHA_CHECK_CODE_CAVE'
native 'MOHA_GET_PE_CERTIFICATE'
native 'MOHA_VERIFY_FILE_SIGNATURE'
native 'MOHA_GET_SESSION_KEY'
native 'MOHA_ENCRYPT_DATA'
native 'MOHA_DECRYPT_DATA'
native 'MOHA_SCAN_CHEAT_SIGNATURES'
native 'MOHA_VERIFY_CODE_HASHES'
native 'MOHA_GET_SHA256'
native 'MOHA_RECORD_VIEW_ANGLE'
native 'MOHA_RECORD_SHOT'
native 'MOHA_ANALYZE_BEHAVIOR'
native 'MOHA_ERASE_HEADER'
native 'MOHA_VERIFY_SELF'
native 'MOHA_VERIFY_SECTION_HASHES'

shared_scripts {
    'obfuscated/configs/anticheat_config.lua',
    'obfuscated/configs/enhanced_config.lua',
    'obfuscated/editable/shared/sh_editme.lua',
}

client_scripts {
    'obfuscated/cl-obfuscated.lua',
    'obfuscated/editable/client/cl_editme.lua',
}

server_scripts {
    '@oxmysql/lib/MySQL.lua',
    'obfuscated/server/anticheat_hook.js',
    'obfuscated/server/ws_server.js',
    'obfuscated/configs/anticheat_webhooks.lua',
    'obfuscated/editable/server/sv_editme.lua',
    'obfuscated/admins/anticheat_admins.lua',
    'obfuscated/sv-core-obfuscated.lua',
    'obfuscated/sv-modules-obfuscated.lua',
}

escrow_ignore {
    'obfuscated/configs/*.lua',
    'obfuscated/admins/*.lua',
    'obfuscated/editable/**/*.lua',
}

ui_page 'html/index.html'

files {
    'client/hashes.json',
    'html/index.html',
    'html/index.js',
    'html/index.css',
    'html/swal-theme.css',
    'html/token_system.js',
    'html/three_detection.js',
    'html/ocr_enhanced.js',
    'html/**/*',
    'locales/*.json',
    'license.api',
}

server_exports {
    'ban', 'addAdmin', 'removeAdmin', 'whitelistPlayer', 'removeWhitelist',
    'isAdmin', 'unban', 'offlineban', 'getConfig', 'getTrustScore',
    'getAISuspicious', 'getAITrustScores', 'checkSQLInjection',
    'getPlayerEvidence', 'getAllEvidence', 'getRiskScore', 'getRiskCategory',
    'getPlayerBehavioralProfile', 'getHWIDFingerprint', 'getHWIDHistory',
    'isHWIDSpoofed', 'getCompositeHWID', 'isSandboxed', 'getSandboxInfo',
    'getLoadedModules', 'getLoaderState', 'getPerformanceReport', 'getDetectionStats',
    'getDetectionsByCategory', 'getAllRules', 'getFeatureFlag', 'getAllFeatureFlags',
    'getAllAppeals', 'getThreatIntelligence', 'getSIEMEvents', 'getTenantAnalytics',
    'getRevenueReport', 'getGeographicThreatData', 'getSyncStatus', 'getCanaryResources',
    'getAllReplaySessions', 'getDMADetections', 'getInjectionDetections',
    'getDriverScanResults', 'getModuleTrustStatus', 'getSecureBootStatus',
}

dependencies {
    '/server:4890',
    '/onesync',
}
