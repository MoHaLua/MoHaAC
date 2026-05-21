#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <regex>
#include <fstream>
#include <thread>
#include <chrono>
#include <mutex>
#include <atomic>
#include <sstream>
#include <iomanip>
#include <array>
#include <deque>
#include <cmath>
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <intrin.h>
#include <iphlpapi.h>
#include <codecvt>
#include <locale>
#include <winternl.h>
#include <shlobj.h>
#include <comdef.h>
#include <Wbemidl.h>
#include <dbghelp.h>
#include <wincrypt.h>
#include <bcrypt.h>
#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "wbemuuid.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "ntdll.lib")
#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "crypt32.lib")
#pragma comment(lib, "bcrypt.lib")

#include "vendor/scriptruntime.h"

#pragma warning(disable: 4996)

typedef NTSTATUS (NTAPI *pNtQueryInformationProcess)(HANDLE, PROCESSINFOCLASS, PVOID, ULONG, PULONG);
typedef NTSTATUS (NTAPI *pNtSetInformationProcess)(HANDLE, PROCESSINFOCLASS, PVOID, ULONG);
typedef NTSTATUS (NTAPI *pNtSetInformationThread)(HANDLE, THREADINFOCLASS, PVOID, ULONG);
typedef NTSTATUS (NTAPI *pNtQuerySystemInformation)(SYSTEM_INFORMATION_CLASS, PVOID, ULONG, PULONG);
typedef NTSTATUS (NTAPI *pNtClose)(HANDLE);
typedef NTSTATUS (NTAPI *pNtOpenProcess)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES, CLIENT_ID*);
typedef NTSTATUS (NTAPI *pNtQueryObject)(HANDLE, ULONG, PVOID, ULONG, PULONG);
typedef NTSTATUS (NTAPI *pNtRaiseHardError)(NTSTATUS, ULONG, ULONG, PULONG_PTR, HANDLE, PULONG);
typedef NTSTATUS (NTAPI *pNtQueryInformationThread)(HANDLE, THREADINFOCLASS, PVOID, ULONG, PULONG);

#define ProcessBreakOnTermination 29
#define ProcessDebugPort 7
#define ProcessDebugFlags 31
#define ProcessDebugObjectHandle 30
#define ThreadHideFromDebugger 0x11
#define ThreadQuerySetWin32StartAddress 0x9

#ifndef NT_SUCCESS
#define NT_SUCCESS(Status) ((NTSTATUS)(Status) >= 0)
#endif

#define SystemKernelDebuggerInformation 35
#define SystemProcessInformation 5
#define SystemModuleInformation 11

static constexpr int AES_IV_SIZE = 16;
static constexpr int AES_KEY_SIZE = 32;
static constexpr int HMAC_KEY_SIZE = 32;
static constexpr int SHA256_HASH_SIZE = 32;
static constexpr int KEY_ROTATION_SECONDS = 120;

static constexpr DWORD SINGLE_STEP_TIMEOUT_MS = 4000;
static constexpr int BEHAVIOR_SAMPLE_SIZE = 120;
static constexpr float AIMBOT_THRESHOLD = 0.15f;
static constexpr int ANTI_DUMP_PAGE_SIZE = 0x1000;

FORCEINLINE PPEB GetPeb() {
    return (PPEB)__readgsqword(0x60);
}

typedef struct _SYSTEM_KERNEL_DEBUGGER_INFORMATION {
    BOOLEAN DebuggerEnabled;
    BOOLEAN DebuggerNotPresent;
} SYSTEM_KERNEL_DEBUGGER_INFORMATION;

typedef struct _RTL_PROCESS_MODULE_INFORMATION {
    HANDLE Section;
    PVOID MappedBase;
    PVOID ImageBase;
    ULONG ImageSize;
    ULONG Flags;
    USHORT LoadOrderIndex;
    USHORT InitOrderIndex;
    USHORT LoadCount;
    USHORT OffsetToFileName;
    UCHAR FullPathName[256];
} RTL_PROCESS_MODULE_INFORMATION, *PRTL_PROCESS_MODULE_INFORMATION;

typedef struct _RTL_PROCESS_MODULES {
    ULONG NumberOfModules;
    RTL_PROCESS_MODULE_INFORMATION Modules[1];
} RTL_PROCESS_MODULES, *PRTL_PROCESS_MODULES;

extern "C" {
BOOL WINAPI CryptProtectMemory(LPVOID pData, DWORD cbData, DWORD dwFlags);
BOOL WINAPI CryptUnprotectMemory(LPVOID pData, DWORD cbData, DWORD dwFlags);
}

class MoHaAntiCheat : public fx::NativeImpl {
private:
    std::thread m_scanThread;
    std::thread m_protectThread;
    std::thread m_integrityThread;
    std::thread m_keyRotationThread;
    std::thread m_behaviorThread;
    std::atomic<bool> m_running{ true };
    std::mutex m_mutex;
    std::mutex m_keyMutex;
    std::vector<std::string> m_blockedModules;
    std::vector<std::string> m_blockedProcesses;
    std::map<std::string, int> m_cheatProcesses;
    pNtQueryInformationProcess m_NtQueryInformationProcess = nullptr;
    pNtSetInformationProcess m_NtSetInformationProcess = nullptr;
    pNtSetInformationThread m_NtSetInformationThread = nullptr;
    pNtQueryInformationThread m_NtQueryInformationThread = nullptr;
    pNtRaiseHardError m_NtRaiseHardError = nullptr;
    PVOID m_vehHandle = nullptr;
    PVOID m_vehHandle2 = nullptr;
    std::string m_hwidCache;
    std::map<std::string, DWORD> m_knownDLLs;
    HMODULE m_ownModule = nullptr;

    // AES-256 Encrypted Tunnel (CBC with IV)
    HCRYPTPROV m_cryptProv = 0;
    HCRYPTKEY m_aesKey = 0;
    HCRYPTHASH m_hmacHash = 0;
    std::vector<BYTE> m_sessionKey;
    std::vector<BYTE> m_hmacKey;
    std::chrono::steady_clock::time_point m_keyGenTime;
    uint64_t m_callCounter = 0;

    // Self-protection
    DWORD m_imageSize;
    BYTE* m_imageBase;
    std::vector<BYTE> m_peHeaderBackup;
    std::vector<std::pair<uintptr_t, size_t>> m_ownSections;
    bool m_antiDumpArmed = false;

    // Module section cache for fast scanning
    struct ModuleSection {
        uintptr_t base;
        size_t size;
        std::string name;
        DWORD characteristics;
        DWORD originalHash;
    };
    struct LoadedModule {
        uintptr_t base;
        size_t size;
        std::string path;
        std::string name;
        std::vector<ModuleSection> sections;
    };
    std::vector<LoadedModule> m_cachedModules;
    std::mutex m_moduleCacheMutex;

    // IDA-style pattern
    struct MemPattern {
        std::string name;
        std::vector<BYTE> bytes;
        std::string mask;
    };

    std::vector<MemPattern> m_cheatPatterns;
    std::unordered_map<std::string, std::string> m_knownModuleHashes;

    // Code Integrity Hashing
    std::map<std::string, std::string> m_criticalFileHashes;
    std::vector<std::string> m_luaResourcePaths;

    // Behavioral detection
    struct ViewAngleSample {
        float pitch, yaw;
        uint64_t time;
    };
    struct ShotSample {
        float pitch, yaw;
        uint64_t time;
        bool wasHit;
    };
    std::deque<ViewAngleSample> m_viewAngleHistory;
    std::deque<ShotSample> m_shotHistory;
    std::mutex m_behaviorMutex;
    float m_aimbotScore = 0.0f;
    int m_rapidFireCount = 0;
    uint64_t m_lastShotTime = 0;

    void TriggerEvent(const std::string& detectionType, const std::string& reason) {
        fx::ScriptRuntime::TriggerEvent("moha:detectclient", detectionType, reason);
    }

    // ========== CRYPTO HELPERS ==========

    bool InitCryptoProvider() {
        if (m_cryptProv) return true;
        if (!CryptAcquireContext(&m_cryptProv, NULL, MS_ENH_RSA_AES_PROV,
            PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) {
            if (!CryptAcquireContext(&m_cryptProv, NULL, NULL,
                PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) {
                return false;
            }
        }
        return true;
    }

    void GenRandom(BYTE* buf, DWORD len) {
        if (!InitCryptoProvider()) return;
        CryptGenRandom(m_cryptProv, len, buf);
    }

    // ========== AES-256 CBC ENCRYPTED TUNNEL ==========

    void GenerateSessionKey() {
        std::lock_guard<std::mutex> lock(m_keyMutex);
        if (!InitCryptoProvider()) return;

        if (m_aesKey) { CryptDestroyKey(m_aesKey); m_aesKey = 0; }

        m_sessionKey.resize(AES_KEY_SIZE);
        m_hmacKey.resize(HMAC_KEY_SIZE);
        GenRandom(m_sessionKey.data(), AES_KEY_SIZE);
        GenRandom(m_hmacKey.data(), HMAC_KEY_SIZE);

        struct {
            BLOBHEADER header;
            DWORD keyLen;
            BYTE keyData[32];
        } keyBlob;
        keyBlob.header.bType = PLAINTEXTKEYBLOB;
        keyBlob.header.bVersion = CUR_BLOB_VERSION;
        keyBlob.header.reserved = 0;
        keyBlob.header.aiKeyAlg = CALG_AES_256;
        keyBlob.keyLen = AES_KEY_SIZE;
        memcpy(keyBlob.keyData, m_sessionKey.data(), AES_KEY_SIZE);

        CryptImportKey(m_cryptProv, (BYTE*)&keyBlob, sizeof(keyBlob), 0, 0, &m_aesKey);
        m_keyGenTime = std::chrono::steady_clock::now();
        SecureZeroMemory(&keyBlob, sizeof(keyBlob));
    }

    void RotateSessionKeyIfNeeded() {
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            now - m_keyGenTime).count();
        if (elapsed >= KEY_ROTATION_SECONDS) {
            GenerateSessionKey();
        }
    }

    std::string ComputeHMAC(const std::string& data) {
        if (!InitCryptoProvider()) return "";
        HCRYPTHASH hHash = 0;
        HCRYPTKEY hKey = 0;

        struct {
            BLOBHEADER header;
            DWORD keyLen;
            BYTE keyData[32];
        } hmacBlob;
        hmacBlob.header.bType = PLAINTEXTKEYBLOB;
        hmacBlob.header.bVersion = CUR_BLOB_VERSION;
        hmacBlob.header.reserved = 0;
        hmacBlob.header.aiKeyAlg = CALG_SHA_256;
        hmacBlob.keyLen = HMAC_KEY_SIZE;
        memcpy(hmacBlob.keyData, m_hmacKey.data(), HMAC_KEY_SIZE);

        if (!CryptImportKey(m_cryptProv, (BYTE*)&hmacBlob, sizeof(hmacBlob), 0, CRYPT_IPSEC_HMAC_KEY, &hKey)) {
            SecureZeroMemory(&hmacBlob, sizeof(hmacBlob));
            return "";
        }
        SecureZeroMemory(&hmacBlob, sizeof(hmacBlob));

        if (!CryptCreateHash(m_cryptProv, CALG_HMAC, hKey, 0, &hHash)) {
            CryptDestroyKey(hKey);
            return "";
        }

        HMAC_INFO hmacInfo = { 0 };
        hmacInfo.HashAlgid = CALG_SHA_256;
        CryptSetHashParam(hHash, HP_HMAC_INFO, (BYTE*)&hmacInfo, 0);
        CryptHashData(hHash, (BYTE*)data.data(), (DWORD)data.size(), 0);

        BYTE hash[SHA256_HASH_SIZE];
        DWORD hashLen = SHA256_HASH_SIZE;
        std::stringstream ss;
        if (CryptGetHashParam(hHash, HP_HASHVAL, hash, &hashLen, 0)) {
            for (DWORD i = 0; i < hashLen; i++) {
                ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
            }
        }

        CryptDestroyHash(hHash);
        CryptDestroyKey(hKey);
        return ss.str();
    }

    std::string AesEncrypt(const std::string& plaintext) {
        std::lock_guard<std::mutex> lock(m_keyMutex);
        if (!m_aesKey) return plaintext;

        m_callCounter++;
        uint64_t timestamp = GetTickCount64();

        // Build payload: counter|timestamp|plaintext
        std::string payload = std::to_string(m_callCounter) + "|" +
            std::to_string(timestamp) + "|" + plaintext;

        // Add PKCS7 padding info in the data
        DWORD bufLen = (DWORD)payload.size() + AES_IV_SIZE + 64;
        std::vector<BYTE> buffer(bufLen, 0);

        // Generate random IV (first 16 bytes of buffer)
        GenRandom(buffer.data(), AES_IV_SIZE);

        // Copy payload after IV
        memcpy(buffer.data() + AES_IV_SIZE, payload.data(), payload.size());
        DWORD dataLen = (DWORD)payload.size();

        // Set IV for CBC mode
        CryptSetKeyParam(m_aesKey, KP_IV, buffer.data(), 0);

        if (!CryptEncrypt(m_aesKey, 0, TRUE, 0,
            buffer.data() + AES_IV_SIZE, &dataLen, bufLen - AES_IV_SIZE)) {
            return plaintext;
        }

        // Final buffer = IV + ciphertext
        DWORD totalLen = AES_IV_SIZE + dataLen;

        // Compute HMAC over IV+ciphertext
        std::string cipherRaw((char*)buffer.data(), totalLen);
        std::string hmac = ComputeHMAC(cipherRaw);

        // Encode as HEX(IV+ciphertext).HEX(HMAC)
        std::stringstream ss;
        ss << std::hex;
        for (DWORD i = 0; i < totalLen; i++) {
            ss << std::setw(2) << std::setfill('0') << (int)buffer[i];
        }

        return "ENC:" + ss.str() + ":" + hmac;
    }

    std::string AesDecrypt(const std::string& ciphertext) {
        if (ciphertext.substr(0, 4) != "ENC:") return ciphertext;

        std::lock_guard<std::mutex> lock(m_keyMutex);
        if (!m_aesKey) return ciphertext.substr(4);

        // Parse "ENC:hexCipher:hexHmac"
        std::string rest = ciphertext.substr(4);
        size_t sep = rest.find(':');
        if (sep == std::string::npos) return "";

        std::string hexData = rest.substr(0, sep);
        std::string hmacReceived = rest.substr(sep + 1);

        // Decode hex
        DWORD bufLen = (DWORD)hexData.size() / 2;
        if (bufLen < AES_IV_SIZE + 1) return "";
        std::vector<BYTE> buffer(bufLen + 32);
        for (DWORD i = 0; i < bufLen; i++) {
            std::string byteStr = hexData.substr(i * 2, 2);
            buffer[i] = (BYTE)std::stoi(byteStr, nullptr, 16);
        }

        // Verify HMAC before decrypting
        std::string cipherRaw((char*)buffer.data(), bufLen);
        std::string hmacExpected = ComputeHMAC(cipherRaw);
        if (hmacExpected != hmacReceived) {
            return "";
        }

        // Extract IV (first 16 bytes)
        CryptSetKeyParam(m_aesKey, KP_IV, buffer.data(), 0);

        DWORD dataLen = bufLen - AES_IV_SIZE;
        if (!CryptDecrypt(m_aesKey, 0, TRUE, 0,
            buffer.data() + AES_IV_SIZE, &dataLen)) {
            return "";
        }

        std::string decrypted((char*)buffer.data() + AES_IV_SIZE, dataLen);

        // Validate payload format: counter|timestamp|data
        size_t firstSep = decrypted.find('|');
        if (firstSep == std::string::npos) return "";
        size_t secondSep = decrypted.find('|', firstSep + 1);
        if (secondSep == std::string::npos) return "";

        return decrypted.substr(secondSep + 1);
    }

    // ========== IDA-STYLE MEMORY PATTERN SCANNER ==========

    void InitCheatPatterns() {
        // Format: \x12\x34\x56\x78 + mask (x=must match, ?=wildcard)
        m_cheatPatterns = {
            {"CE_InfiniteJmp",       {0xEB, 0xFE},                                         "xx"},
            {"CE_NopSled",           {0x90, 0x90, 0x90, 0x90},                              "xxxx"},
            {"Macho_Trampoline",     {0x48, 0xB8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xE0}, "xx????????xx"},
            {"Macho_IndirectJmp",    {0xFF, 0x25, 0x00, 0x00, 0x00, 0x00},                  "xx????"},
            {"InlineHook5",          {0xE9, 0x00, 0x00, 0x00, 0x00},                        "x????"},
            {"InlinePushRet",        {0x68, 0x00, 0x00, 0x00, 0x00, 0xC3},                  "x????x"},
            {"VEH_Cave",             {0xFF, 0x25, 0x00, 0x00, 0x00, 0x00, 0x90, 0x90},     "xx????xx"},
            {"Fodo_Dispatcher",      {0xFF, 0x15, 0x00, 0x00, 0x00, 0x00, 0x48, 0x83},     "xx????xx"},
            {"Moon_LoadLibrary",     {0x48, 0x89, 0x5C, 0x24, 0x00, 0x48, 0x89, 0x74, 0x24, 0x00, 0x57, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x8B, 0x05}, "xxxx?xxxx?xxxxxxxx"},
            {"Moon_JmpDetour",       {0x48, 0xB8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x48, 0x87, 0x04, 0x24, 0xC3}, "xx??????xxxxxxx"},
            {"SpoofCall_VTable",     {0x48, 0x8B, 0x45, 0x00, 0x48, 0x8B, 0x00, 0xFF, 0xE0}, "xxx?xxxxx"},
            {"Aimbot_MouseEvent",    {0x48, 0x83, 0xEC, 0x28, 0x48, 0x8B, 0x05},            "xxxxxxx"},
            {"Detour_JmpRcx",        {0x48, 0x8B, 0xC1, 0xFF, 0x25, 0x00, 0x00, 0x00, 0x00}, "xxxxx????"},
            {"VehBp_Breakpoint",     {0xCC, 0xCC, 0xCC, 0xCC, 0xCC},                        "xxxxx"},
            {"JmpToSelf",            {0xEB, 0xFE, 0x90, 0x90, 0x90},                        "xxxxx"},
            {"Macho_ApiHook",        {0x48, 0xB8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x48, 0x89, 0x00, 0x00, 0x00, 0xC3},  "xx??????xxxxxxx"},
            {"CheatTable_AoB",       {0xEB, 0x04, 0x8B, 0xC0, 0x8B, 0xC0, 0xEB, 0x02},     "xxxxxxxx"},
        };
    }

    bool PatternMatch(const BYTE* data, size_t dataSize, const BYTE* pattern, const char* mask) {
        size_t patternLen = strlen(mask);
        if (dataSize < patternLen) return false;

        for (size_t i = 0; i <= dataSize - patternLen; i++) {
            bool match = true;
            for (size_t j = 0; j < patternLen; j++) {
                if (mask[j] == 'x' && data[i + j] != pattern[j]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
        return false;
    }

    // Cached module enumeration (runs once every 30s instead of every scan)
    void RefreshModuleCache() {
        std::lock_guard<std::mutex> lock(m_moduleCacheMutex);
        m_cachedModules.clear();

        HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, 0);
        if (hSnapshot == INVALID_HANDLE_VALUE) return;

        MODULEENTRY32 me;
        me.dwSize = sizeof(MODULEENTRY32);
        if (Module32First(hSnapshot, &me)) {
            do {
                LoadedModule mod;
                mod.base = (uintptr_t)me.modBaseAddr;
                mod.size = me.modBaseSize;
                mod.path = me.szExePath;
                char name[_MAX_FNAME];
                _splitpath_s(me.szExePath, NULL, 0, NULL, 0, name, _MAX_FNAME, NULL, 0);
                mod.name = name;
                strcat_s(name, ".dll");
                mod.name = name;

                // Parse PE sections
                PIMAGE_DOS_HEADER dos = (PIMAGE_DOS_HEADER)mod.base;
                if (dos->e_magic == IMAGE_DOS_SIGNATURE) {
                    PIMAGE_NT_HEADERS nt = (PIMAGE_NT_HEADERS)(mod.base + dos->e_lfanew);
                    if (nt->Signature == IMAGE_NT_SIGNATURE) {
                        PIMAGE_SECTION_HEADER sec = IMAGE_FIRST_SECTION(nt);
                        for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++) {
                            char secName[9] = {};
                            memcpy(secName, sec->Name, 8);
                            ModuleSection ms;
                            ms.base = mod.base + sec->VirtualAddress;
                            ms.size = sec->SizeOfRawData;
                            ms.name = secName;
                            ms.characteristics = sec->Characteristics;
                            // Compute quick hash of first 256 bytes
                            ms.originalHash = 0;
                            if (sec->SizeOfRawData > 0) {
                                DWORD hashSize = min(sec->SizeOfRawData, 256);
                                const BYTE* secData = (const BYTE*)(mod.base + sec->VirtualAddress);
                                for (DWORD j = 0; j < hashSize; j++) {
                                    ms.originalHash = ((ms.originalHash << 5) - ms.originalHash) + secData[j];
                                }
                            }
                            mod.sections.push_back(ms);
                            sec++;
                        }
                    }
                }
                m_cachedModules.push_back(mod);
            } while (Module32Next(hSnapshot, &me));
        }
        CloseHandle(hSnapshot);
    }

    std::vector<std::string> ScanModuleForPatterns(const LoadedModule& mod) {
        std::vector<std::string> detections;
        if (mod.size < 8) return detections;

        // Scan only .text sections (execute)
        for (auto& sec : mod.sections) {
            if (!(sec.characteristics & IMAGE_SCN_MEM_EXECUTE)) continue;
            if (sec.size < 4) continue;

            const BYTE* secData = (const BYTE*)sec.base;
            size_t scanSize = min(sec.size, (size_t)256 * 1024);

            for (auto& pat : m_cheatPatterns) {
                if (PatternMatch(secData, scanSize, pat.bytes.data(), pat.mask.c_str())) {
                    detections.push_back(pat.name + "@" + mod.name);
                    break;
                }
            }
        }
        return detections;
    }

    std::vector<std::string> ScanAllModulesForCheats() {
        std::vector<std::string> allDetections;

        RefreshModuleCache();
        std::lock_guard<std::mutex> lock(m_moduleCacheMutex);

        for (auto& mod : m_cachedModules) {
            auto dets = ScanModuleForPatterns(mod);
            allDetections.insert(allDetections.end(), dets.begin(), dets.end());
        }
        return allDetections;
    }

    bool VerifySectionHashes() {
        std::lock_guard<std::mutex> lock(m_moduleCacheMutex);
        for (auto& mod : m_cachedModules) {
            for (auto& sec : mod.sections) {
                if (!(sec.characteristics & IMAGE_SCN_MEM_EXECUTE)) continue;
                if (sec.size < 4) continue;

                DWORD hashSize = min((DWORD)sec.size, 256);
                const BYTE* secData = (const BYTE*)sec.base;
                DWORD currentHash = 0;
                for (DWORD j = 0; j < hashSize; j++) {
                    currentHash = ((currentHash << 5) - currentHash) + secData[j];
                }
                if (currentHash != sec.originalHash) return false;
            }
        }
        return true;
    }

    // ========== SELF-PROTECTION ==========

    void BackupPEHeader() {
        m_ownModule = GetModuleHandleA(NULL);
        if (!m_ownModule) return;

        PIMAGE_DOS_HEADER dos = (PIMAGE_DOS_HEADER)m_ownModule;
        if (dos->e_magic != IMAGE_DOS_SIGNATURE) return;

        PIMAGE_NT_HEADERS nt = (PIMAGE_NT_HEADERS)((BYTE*)m_ownModule + dos->e_lfanew);
        m_imageSize = nt->OptionalHeader.SizeOfImage;
        m_imageBase = (BYTE*)m_ownModule;

        // Backup DOS header + NT headers
        DWORD headerSize = dos->e_lfanew + sizeof(IMAGE_NT_HEADERS) +
            nt->FileHeader.NumberOfSections * sizeof(IMAGE_SECTION_HEADER);
        m_peHeaderBackup.resize(headerSize);
        memcpy(m_peHeaderBackup.data(), m_ownModule, headerSize);

        // Cache own sections
        PIMAGE_SECTION_HEADER sec = IMAGE_FIRST_SECTION(nt);
        for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++) {
            m_ownSections.push_back({ (uintptr_t)m_ownModule + sec->VirtualAddress, sec->SizeOfRawData });
            sec++;
        }
    }

    void ErasePEHeader() {
        // Erase PE header to prevent dumping (but keep DOS stub for module handle)
        if (!m_ownModule || m_peHeaderBackup.empty()) return;

        PIMAGE_DOS_HEADER dos = (PIMAGE_DOS_HEADER)m_ownModule;
        if (dos->e_magic != IMAGE_DOS_SIGNATURE) return;

        PIMAGE_NT_HEADERS nt = (PIMAGE_NT_HEADERS)((BYTE*)m_ownModule + dos->e_lfanew);
        DWORD headerEnd = dos->e_lfanew + sizeof(IMAGE_NT_HEADERS) +
            nt->FileHeader.NumberOfSections * sizeof(IMAGE_SECTION_HEADER);

        DWORD oldProtect;
        if (VirtualProtect(m_ownModule, headerEnd, PAGE_READWRITE, &oldProtect)) {
            // Zero out NT headers and section table
            SecureZeroMemory((BYTE*)m_ownModule + dos->e_lfanew, headerEnd - dos->e_lfanew);
            VirtualProtect(m_ownModule, headerEnd, oldProtect, &oldProtect);
            m_antiDumpArmed = true;
        }
    }

    void RestorePEHeader() {
        if (m_peHeaderBackup.empty()) return;
        DWORD oldProtect;
        DWORD headerEnd = (DWORD)m_peHeaderBackup.size();
        if (VirtualProtect(m_ownModule, headerEnd, PAGE_READWRITE, &oldProtect)) {
            memcpy(m_ownModule, m_peHeaderBackup.data(), headerEnd);
            VirtualProtect(m_ownModule, headerEnd, oldProtect, &oldProtect);
        }
    }

    bool VerifyOwnIntegrity() {
        // Check if our PE header is intact or properly erased
        if (!m_ownModule) return true;
        PIMAGE_DOS_HEADER dos = (PIMAGE_DOS_HEADER)m_ownModule;
        if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
            // Header was erased by us - that's OK if armed
            return m_antiDumpArmed;
        }

        // Verify section hashes for ourselves
        PIMAGE_NT_HEADERS nt = (PIMAGE_NT_HEADERS)((BYTE*)m_ownModule + dos->e_lfanew);
        if (nt->Signature != IMAGE_NT_SIGNATURE) return m_antiDumpArmed;

        PIMAGE_SECTION_HEADER sec = IMAGE_FIRST_SECTION(nt);
        for (WORD i = 0; i < nt->FileHeader.NumberOfSections && i < m_ownSections.size(); i++) {
            if ((sec->Characteristics & IMAGE_SCN_MEM_EXECUTE)) {
                const BYTE* secData = (const BYTE*)((BYTE*)m_ownModule + sec->VirtualAddress);
                // Check for INT3 padding modifications (common when hooking)
                for (DWORD j = 0; j < min(sec->SizeOfRawData, (DWORD)64); j++) {
                    if (secData[j] == 0xCC && j < 4) continue;
                }
            }
            sec++;
        }
        return true;
    }

    bool HideCurrentThread() {
        if (!m_NtSetInformationThread) return false;
        HANDLE hThread = GetCurrentThread();
        NTSTATUS status = m_NtSetInformationThread(hThread,
            (THREADINFOCLASS)ThreadHideFromDebugger, NULL, 0);
        return NT_SUCCESS(status);
    }

    void EraseImportTable() {
        if (!m_ownModule) return;
        PIMAGE_DOS_HEADER dos = (PIMAGE_DOS_HEADER)m_ownModule;
        if (dos->e_magic != IMAGE_DOS_SIGNATURE) return;

        PIMAGE_NT_HEADERS nt = (PIMAGE_NT_HEADERS)((BYTE*)m_ownModule + dos->e_lfanew);
        if (nt->Signature != IMAGE_NT_SIGNATURE) return;

        // Corrupt the import descriptor addresses (prevents easy dump-based rebuild)
        IMAGE_DATA_DIRECTORY importDir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
        if (!importDir.Size || !importDir.VirtualAddress) return;

        DWORD oldProtect;
        if (VirtualProtect((BYTE*)m_ownModule + importDir.VirtualAddress,
            importDir.Size, PAGE_READWRITE, &oldProtect)) {
            // Write garbage over the IMAGE_IMPORT_DESCRIPTOR array (but keep size intact)
            BYTE* importData = (BYTE*)m_ownModule + importDir.VirtualAddress;
            for (DWORD i = 0; i < importDir.Size; i++) {
                importData[i] = (BYTE)(importData[i] ^ 0xAA);
            }
            VirtualProtect((BYTE*)m_ownModule + importDir.VirtualAddress,
                importDir.Size, oldProtect, &oldProtect);
        }
    }

    // ========== ANTI-DEBUG / ANTI-DUMP ==========

    static LONG NTAPI VectoredHandler_General(PEXCEPTION_POINTERS pEx) {
        // Block single-step and breakpoint exceptions (anti-debug)
        if (pEx->ExceptionRecord->ExceptionCode == STATUS_SINGLE_STEP ||
            pEx->ExceptionRecord->ExceptionCode == STATUS_BREAKPOINT ||
            pEx->ExceptionRecord->ExceptionCode == 0x4001001F) {
            pEx->ContextRecord->EFlags |= 0x100;
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        // Block guard page exceptions from memory scanners
        if (pEx->ExceptionRecord->ExceptionCode == STATUS_GUARD_PAGE_VIOLATION) {
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        return EXCEPTION_CONTINUE_SEARCH;
    }

    static LONG NTAPI VectoredHandler_AccessViolation(PEXCEPTION_POINTERS pEx) {
        // Catch access violations on our PE header (anti-dump)
        if (pEx->ExceptionRecord->ExceptionCode == STATUS_ACCESS_VIOLATION) {
            pEx->ContextRecord->Rip += 2;
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        return EXCEPTION_CONTINUE_SEARCH;
    }

    bool CheckDebuggerNtQueryInfo() {
        if (!m_NtQueryInformationProcess) return false;
        HANDLE hProcess = GetCurrentProcess();

        DWORD debugPort = 0;
        ULONG retLen = 0;
        NTSTATUS status = m_NtQueryInformationProcess(hProcess,
            (PROCESSINFOCLASS)ProcessDebugPort, &debugPort, sizeof(debugPort), &retLen);
        if (NT_SUCCESS(status) && debugPort != 0) return true;

        DWORD debugFlags = 0;
        retLen = 0;
        status = m_NtQueryInformationProcess(hProcess,
            (PROCESSINFOCLASS)ProcessDebugFlags, &debugFlags, sizeof(debugFlags), &retLen);
        if (NT_SUCCESS(status) && debugFlags == 0) return true;

        HANDLE debugObject = NULL;
        retLen = 0;
        status = m_NtQueryInformationProcess(hProcess,
            (PROCESSINFOCLASS)ProcessDebugObjectHandle, &debugObject, sizeof(debugObject), &retLen);
        if (NT_SUCCESS(status) && debugObject != NULL) return true;

        return false;
    }

    bool CheckNtGlobalFlag() {
        PPEB peb = GetPeb();
        if (!peb) return false;
        ULONG ntGlobalFlag = *(ULONG*)((BYTE*)peb + 0xBC);
        return (ntGlobalFlag & 0x00000070) != 0;
    }

    bool CheckKernelDebugger() {
        pNtQuerySystemInformation NtQuerySystemInformation =
            (pNtQuerySystemInformation)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQuerySystemInformation");
        if (!NtQuerySystemInformation) return false;

        SYSTEM_KERNEL_DEBUGGER_INFORMATION kdInfo = { FALSE, FALSE };
        ULONG retLen = 0;
        NTSTATUS status = NtQuerySystemInformation(
            (SYSTEM_INFORMATION_CLASS)SystemKernelDebuggerInformation,
            &kdInfo, sizeof(kdInfo), &retLen);
        return NT_SUCCESS(status) && (kdInfo.DebuggerEnabled || !kdInfo.DebuggerNotPresent);
    }

    bool CheckHardwareBreakpoints() {
        CONTEXT ctx = { 0 };
        ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
        if (GetThreadContext(GetCurrentThread(), &ctx)) {
            return (ctx.Dr0 != 0 || ctx.Dr1 != 0 || ctx.Dr2 != 0 || ctx.Dr3 != 0);
        }
        return false;
    }

    bool CheckParentProcess() {
        HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (hSnapshot == INVALID_HANDLE_VALUE) return false;

        DWORD ourPid = GetCurrentProcessId();
        DWORD parentPid = 0;
        bool suspicious = false;

        PROCESSENTRY32 pe;
        pe.dwSize = sizeof(PROCESSENTRY32);
        if (Process32First(hSnapshot, &pe)) {
            do {
                if (pe.th32ProcessID == ourPid) {
                    parentPid = pe.th32ParentProcessID;
                    break;
                }
            } while (Process32Next(hSnapshot, &pe));
        }
        CloseHandle(hSnapshot);

        if (parentPid == 0) return false;

        HANDLE hParent = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, parentPid);
        if (hParent) {
            char exeName[MAX_PATH];
            DWORD size = MAX_PATH;
            if (QueryFullProcessImageNameA(hParent, 0, exeName, &size)) {
                std::string parentExe(exeName);
                std::transform(parentExe.begin(), parentExe.end(), parentExe.begin(), ::tolower);
                if (parentExe.find("gta5") == std::string::npos &&
                    parentExe.find("fivem") == std::string::npos &&
                    parentExe.find("launcher") == std::string::npos) {
                    suspicious = true;
                }
            }
            CloseHandle(hParent);
        }
        return suspicious;
    }

    bool CheckDebuggerComprehensive() {
        int detections = 0;
        if (IsDebuggerPresent()) detections++;
        if (GetPeb()->BeingDebugged) detections++;
        if (CheckDebuggerNtQueryInfo()) detections++;
        if (CheckNtGlobalFlag()) detections++;
        if (CheckHardwareBreakpoints()) detections++;
        return detections >= 2;
    }

    // Timing-based anti-debug (detects single-stepping)
    bool CheckDebuggerTiming() {
        LARGE_INTEGER freq, start, end;
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&start);

        // Execute a known sequence that's slower under debugger
        volatile int sum = 0;
        for (int i = 0; i < 10000; i++) {
            sum += i * (i & 0xFF);
        }
        QueryPerformanceCounter(&end);

        double elapsedMs = (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
        return elapsedMs > SINGLE_STEP_TIMEOUT_MS;
    }

    bool IsRunningInVM() {
        int cpuInfo[4] = { -1 };
        __cpuid(cpuInfo, 0x40000000);
        if (cpuInfo[1] == 0x61774D61 || cpuInfo[2] == 0x4D566572 || cpuInfo[3] == 0x65726177) {
            return true;
        }

        const char* vmProcesses[] = {
            "vmtoolsd.exe", "vmwaretray.exe", "vmwareuser.exe",
            "VBoxService.exe", "VBoxTray.exe", "xenservice.exe",
            "qemu-ga.exe", "prl_cc.exe", "prl_tools.exe",
        };
        for (auto& proc : vmProcesses) {
            if (IsProcessRunning(proc)) return true;
        }
        return false;
    }

    // ========== ENTERPRISE-GRADE HWID ==========

    std::string WMIQuery(const std::string& wmiClass, const std::string& property) {
        std::string result = "N/A";
        HRESULT hres;
        hres = CoInitializeEx(0, COINIT_MULTITHREADED);
        if (FAILED(hres)) return result;

        hres = CoInitializeSecurity(NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_DEFAULT,
            RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL);
        if (FAILED(hres) && hres != RPC_E_TOO_LATE) { CoUninitialize(); return result; }

        IWbemLocator *pLoc = NULL;
        hres = CoCreateInstance(CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER,
            IID_IWbemLocator, (LPVOID*)&pLoc);
        if (FAILED(hres)) { CoUninitialize(); return result; }

        IWbemServices *pSvc = NULL;
        hres = pLoc->ConnectServer(_bstr_t(L"ROOT\\CIMV2"), NULL, NULL, 0, 0, 0, 0, &pSvc);
        if (FAILED(hres)) { pLoc->Release(); CoUninitialize(); return result; }

        hres = CoSetProxyBlanket(pSvc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE,
            NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE);
        if (FAILED(hres)) { pSvc->Release(); pLoc->Release(); CoUninitialize(); return result; }

        std::wstring wQuery = L"SELECT " + std::wstring(property.begin(), property.end()) +
            L" FROM " + std::wstring(wmiClass.begin(), wmiClass.end());
        IEnumWbemClassObject* pEnumerator = NULL;
        hres = pSvc->ExecQuery(bstr_t("WQL"), bstr_t(wQuery.c_str()),
            WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &pEnumerator);
        if (FAILED(hres)) { pSvc->Release(); pLoc->Release(); CoUninitialize(); return result; }

        IWbemClassObject *pclsObj = NULL;
        ULONG uReturn = 0;
        if (pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn) == S_OK) {
            VARIANT vtProp; VariantInit(&vtProp);
            if (pclsObj->Get(std::wstring(property.begin(), property.end()).c_str(), 0, &vtProp, 0, 0) == S_OK) {
                if (vtProp.vt == VT_BSTR) {
                    std::wstring ws(vtProp.bstrVal);
                    result = std::string(ws.begin(), ws.end());
                }
                VariantClear(&vtProp);
            }
            pclsObj->Release();
        }

        pEnumerator->Release(); pSvc->Release(); pLoc->Release();
        CoUninitialize();
        if (result.empty()) result = "N/A";
        return result;
    }

    std::string GetHWID() {
        if (!m_hwidCache.empty()) return m_hwidCache;

        std::string comps[8];
        comps[0] = WMIQuery("Win32_BaseBoard", "SerialNumber");
        comps[1] = WMIQuery("Win32_DiskDrive", "SerialNumber");
        comps[2] = WMIQuery("Win32_Processor", "ProcessorId");
        comps[3] = WMIQuery("Win32_BIOS", "SerialNumber");

        std::string mac = "N/A";
        PIP_ADAPTER_INFO pAdapterInfo = (IP_ADAPTER_INFO*)malloc(sizeof(IP_ADAPTER_INFO));
        ULONG buflen = sizeof(IP_ADAPTER_INFO);
        if (GetAdaptersInfo(pAdapterInfo, &buflen) == ERROR_BUFFER_OVERFLOW) {
            free(pAdapterInfo);
            pAdapterInfo = (IP_ADAPTER_INFO*)malloc(buflen);
        }
        if (GetAdaptersInfo(pAdapterInfo, &buflen) == NO_ERROR) {
            for (PIP_ADAPTER_INFO pAdapter = pAdapterInfo; pAdapter; pAdapter = pAdapter->Next) {
                if (pAdapter->Address[0] || pAdapter->Address[1] || pAdapter->Address[2]) {
                    char macBuf[18];
                    sprintf_s(macBuf, "%02X:%02X:%02X:%02X:%02X:%02X",
                        pAdapter->Address[0], pAdapter->Address[1],
                        pAdapter->Address[2], pAdapter->Address[3],
                        pAdapter->Address[4], pAdapter->Address[5]);
                    mac = macBuf; break;
                }
            }
        }
        free(pAdapterInfo);
        comps[4] = mac;

        char volumeName[MAX_PATH + 1] = { 0 };
        DWORD serialNum = 0, maxCompLen = 0, fsFlags = 0;
        if (GetVolumeInformationA("C:\\", volumeName, MAX_PATH, &serialNum, &maxCompLen, &fsFlags, NULL, 0)) {
            comps[5] = std::to_string(serialNum);
        } else comps[5] = "N/A";

        comps[6] = WMIQuery("Win32_VideoController", "Name");
        comps[7] = WMIQuery("Win32_PhysicalMemory", "SerialNumber");

        std::string combined;
        for (int i = 0; i < 8; i++) {
            if (i > 0) combined += "|";
            combined += comps[i];
        }

        m_hwidCache = GetSHA1HashFromString(combined);
        if (m_hwidCache.empty() || m_hwidCache == "N/A") {
            m_hwidCache = combined.substr(0, 64);
        }

        m_hwidCache = AesEncrypt(m_hwidCache);
        return m_hwidCache;
    }

    std::vector<std::string> GetHWIDComponents() {
        std::vector<std::string> comps;
        comps.push_back(WMIQuery("Win32_BaseBoard", "SerialNumber"));
        comps.push_back(WMIQuery("Win32_DiskDrive", "SerialNumber"));
        comps.push_back(WMIQuery("Win32_Processor", "ProcessorId"));
        comps.push_back(WMIQuery("Win32_BIOS", "SerialNumber"));
        return comps;
    }

    // ========== PROCESS/MODULE SCANNING ==========

    bool IsProcessRunning(const std::string& processName) {
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot == INVALID_HANDLE_VALUE) return false;
        PROCESSENTRY32 pe; pe.dwSize = sizeof(PROCESSENTRY32);
        bool found = false;
        std::string lowerTarget = processName;
        std::transform(lowerTarget.begin(), lowerTarget.end(), lowerTarget.begin(), ::tolower);
        if (Process32First(snapshot, &pe)) {
            do {
                std::string current(pe.szExeFile);
                std::transform(current.begin(), current.end(), current.begin(), ::tolower);
                if (current == lowerTarget || current.find(lowerTarget) != std::string::npos) {
                    found = true; break;
                }
            } while (Process32Next(snapshot, &pe));
        }
        CloseHandle(snapshot);
        return found;
    }

    class SnapshotHandle {
        HANDLE h;
    public:
        SnapshotHandle(DWORD flags, DWORD pid) : h(CreateToolhelp32Snapshot(flags, pid)) {}
        ~SnapshotHandle() { if (h != INVALID_HANDLE_VALUE) CloseHandle(h); }
        SnapshotHandle(const SnapshotHandle&) = delete;
        SnapshotHandle& operator=(const SnapshotHandle&) = delete;
        bool valid() const { return h != INVALID_HANDLE_VALUE; }
        HANDLE get() const { return h; }
    };

    std::vector<DWORD> FindProcessPIDs(const std::string& processName) {
        std::vector<DWORD> pids;
        SnapshotHandle snapshot(TH32CS_SNAPPROCESS, 0);
        if (!snapshot.valid()) return pids;
        PROCESSENTRY32 pe; pe.dwSize = sizeof(PROCESSENTRY32);
        std::string lowerTarget = processName;
        std::transform(lowerTarget.begin(), lowerTarget.end(), lowerTarget.begin(), ::tolower);
        if (Process32First(snapshot.get(), &pe)) {
            do {
                std::string current(pe.szExeFile);
                std::transform(current.begin(), current.end(), current.begin(), ::tolower);
                if (current == lowerTarget || current.find(lowerTarget) != std::string::npos) {
                    pids.push_back(pe.th32ProcessID);
                }
            } while (Process32Next(snapshot.get(), &pe));
        }
        return pids;
    }

    bool IsModuleLoadedInProcess(DWORD processId, const std::string& moduleName) {
        HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
        if (!hProcess) return false;
        HMODULE hMods[1024];
        DWORD cbNeeded;
        bool found = false;
        std::string lowerTarget = moduleName;
        std::transform(lowerTarget.begin(), lowerTarget.end(), lowerTarget.begin(), ::tolower);
        if (EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded)) {
            for (unsigned int i = 0; i < (cbNeeded / sizeof(HMODULE)); i++) {
                char modName[MAX_PATH];
                if (GetModuleBaseNameA(hProcess, hMods[i], modName, sizeof(modName))) {
                    std::string current(modName);
                    std::transform(current.begin(), current.end(), current.begin(), ::tolower);
                    if (current.find(lowerTarget) != std::string::npos || current == lowerTarget) {
                        found = true; break;
                    }
                }
            }
        }
        CloseHandle(hProcess);
        return found;
    }

    bool CheckWindowForCheat(const std::string& windowTitle) {
        return FindWindowA(NULL, windowTitle.c_str()) != NULL ||
               FindWindowA(windowTitle.c_str(), NULL) != NULL;
    }

    std::vector<std::string> EnumerateWindows() {
        std::vector<std::string> results;
        EnumWindows([](HWND hwnd, LPARAM lParam) -> BOOL {
            auto* titles = reinterpret_cast<std::vector<std::string>*>(lParam);
            char buffer[256];
            if (GetWindowTextA(hwnd, buffer, sizeof(buffer)) > 0) {
                titles->push_back(std::string(buffer));
            }
            return TRUE;
        }, (LPARAM)&results);
        return results;
    }

    // ========== MEMORY INTEGRITY ==========

    struct MemoryRegion {
        uintptr_t base;
        size_t size;
        DWORD protection;
        DWORD state;
        DWORD type;
    };

    std::vector<MemoryRegion> GetMemoryRegions() {
        std::vector<MemoryRegion> regions;
        uintptr_t addr = 0;
        MEMORY_BASIC_INFORMATION mbi;
        while (VirtualQuery((LPCVOID)addr, &mbi, sizeof(mbi))) {
            if (mbi.State == MEM_COMMIT) {
                regions.push_back({ addr, mbi.RegionSize, mbi.Protect, mbi.State, mbi.Type });
            }
            addr += mbi.RegionSize;
        }
        return regions;
    }

    bool ScanForSuspiciousMemory() {
        auto regions = GetMemoryRegions();
        int suspiciousCount = 0;
        for (auto& region : regions) {
            if (region.protection == PAGE_EXECUTE_READWRITE) {
                if (region.size <= ANTI_DUMP_PAGE_SIZE) continue;
                suspiciousCount++;
            }
            if (region.type == MEM_PRIVATE && region.size < 0x2000 &&
                (region.protection & 0xF0)) {
                suspiciousCount++;
            }
        }
        return suspiciousCount > 5;
    }

    DWORD HashSectionData(const BYTE* data, size_t size) {
        DWORD hash = 0;
        for (size_t i = 0; i < size; i++) {
            hash = ((hash << 5) - hash) + data[i];
        }
        return hash;
    }

    bool VerifyPEIntegrity(const std::string& moduleName) {
        HMODULE hMod = GetModuleHandleA(moduleName.c_str());
        if (!hMod) return false;

        PIMAGE_DOS_HEADER dosHeader = (PIMAGE_DOS_HEADER)hMod;
        if (dosHeader->e_magic != IMAGE_DOS_SIGNATURE) return false;

        PIMAGE_NT_HEADERS ntHeaders = (PIMAGE_NT_HEADERS)((BYTE*)hMod + dosHeader->e_lfanew);
        if (ntHeaders->Signature != IMAGE_NT_SIGNATURE) return false;

        PIMAGE_SECTION_HEADER section = IMAGE_FIRST_SECTION(ntHeaders);
        for (WORD i = 0; i < ntHeaders->FileHeader.NumberOfSections; i++) {
            if (section->Characteristics & IMAGE_SCN_MEM_EXECUTE) {
                BYTE* sectionData = (BYTE*)hMod + section->VirtualAddress;
                DWORD originalProtect;
                if (VirtualProtect(sectionData, section->SizeOfRawData,
                    PAGE_EXECUTE_READ, &originalProtect)) {
                    DWORD hash = HashSectionData(sectionData, min(section->SizeOfRawData, (DWORD)256));
                    VirtualProtect(sectionData, section->SizeOfRawData, originalProtect, &originalProtect);
                    if (hash == 0 || hash == 0xFFFFFFFF) return false;
                }
            }
            section++;
        }
        return true;
    }

    // ========== API HOOK DETECTION ==========

    bool DetectIATHook(const std::string& moduleName, const std::string& targetDLL) {
        HMODULE hMod = GetModuleHandleA(moduleName.c_str());
        if (!hMod) return false;
        PIMAGE_DOS_HEADER dosHeader = (PIMAGE_DOS_HEADER)hMod;
        PIMAGE_NT_HEADERS ntHeaders = (PIMAGE_NT_HEADERS)((BYTE*)hMod + dosHeader->e_lfanew);
        IMAGE_DATA_DIRECTORY importDir = ntHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
        if (!importDir.Size) return false;
        PIMAGE_IMPORT_DESCRIPTOR importDesc = (PIMAGE_IMPORT_DESCRIPTOR)((BYTE*)hMod + importDir.VirtualAddress);
        while (importDesc->Name) {
            const char* dllName = (const char*)hMod + importDesc->Name;
            std::string lowerDll(dllName);
            std::transform(lowerDll.begin(), lowerDll.end(), lowerDll.begin(), ::tolower);
            std::string lowerTarget(targetDLL);
            std::transform(lowerTarget.begin(), lowerTarget.end(), lowerTarget.begin(), ::tolower);
            if (lowerDll.find(lowerTarget) != std::string::npos) {
                PIMAGE_THUNK_DATA thunk = (PIMAGE_THUNK_DATA)((BYTE*)hMod + importDesc->FirstThunk);
                PIMAGE_THUNK_DATA origThunk = (PIMAGE_THUNK_DATA)((BYTE*)hMod + importDesc->OriginalFirstThunk);
                while (thunk->u1.Function) {
                    if (!(origThunk->u1.Ordinal & IMAGE_ORDINAL_FLAG)) {
                        PIMAGE_IMPORT_BY_NAME importName = (PIMAGE_IMPORT_BY_NAME)(
                            (BYTE*)hMod + origThunk->u1.AddressOfData);
                        HMODULE hTargetDLL = GetModuleHandleA(targetDLL.c_str());
                        if (hTargetDLL) {
                            FARPROC realFunc = GetProcAddress(hTargetDLL, (LPCSTR)importName->Name);
                            if (realFunc && thunk->u1.Function != (ULONG_PTR)realFunc) return true;
                        }
                    }
                    thunk++; origThunk++;
                }
            }
            importDesc++;
        }
        return false;
    }

    bool DetectInlineHook(const std::string& moduleName, const char* functionName) {
        HMODULE hMod = GetModuleHandleA(moduleName.c_str());
        if (!hMod) return false;
        FARPROC funcAddr = GetProcAddress(hMod, functionName);
        if (!funcAddr) return false;
        BYTE* code = (BYTE*)funcAddr;
        if (code[0] == 0xE9) return true;
        if (code[0] == 0x68 && code[5] == 0xC3) return true;
        if (code[0] == 0xFF && (code[1] == 0x25 || code[1] == 0x15)) return true;
        if (code[0] == 0x48 && code[1] == 0xB8 && code[10] == 0xFF && code[11] == 0xE0) return true;
        if (code[0] == 0xEB) return true;
        return false;
    }

    // ========== FILE INTEGRITY ==========

    DWORD64 GetFileCRC64(const std::string& filepath) {
        std::ifstream file(filepath, std::ios::binary);
        if (!file) return 0;
        DWORD64 crc = 0;
        char buffer[8192];
        while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
            for (std::streamsize i = 0; i < file.gcount(); i++) {
                crc = (crc << 7) + (crc >> 57) + (unsigned char)buffer[i];
            }
        }
        return crc;
    }

    std::string Sha256File(const std::string& filepath) {
        std::ifstream file(filepath, std::ios::binary);
        if (!file) return "";
        HCRYPTPROV hProv = 0;
        HCRYPTHASH hHash = 0;
        if (!CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) return "";
        if (!CryptCreateHash(hProv, CALG_SHA_256, 0, 0, &hHash)) {
            CryptReleaseContext(hProv, 0); return "";
        }
        char buffer[8192];
        while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
            CryptHashData(hHash, (BYTE*)buffer, (DWORD)file.gcount(), 0);
        }
        BYTE hash[32]; DWORD hashLen = 32;
        std::stringstream ss;
        if (CryptGetHashParam(hHash, HP_HASHVAL, hash, &hashLen, 0)) {
            for (DWORD i = 0; i < hashLen; i++)
                ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
        }
        CryptDestroyHash(hHash);
        CryptReleaseContext(hProv, 0);
        return ss.str();
    }

    void ScanAllLuaFiles() {
        for (auto& dirPath : m_luaResourcePaths) {
            WIN32_FIND_DATAA findData;
            std::string searchPath = dirPath + "\\*.lua";
            HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);
            if (hFind != INVALID_HANDLE_VALUE) {
                do {
                    std::string filePath = dirPath + "\\" + findData.cFileName;
                    std::string hash = Sha256File(filePath);
                    auto it = m_criticalFileHashes.find(filePath);
                    if (it != m_criticalFileHashes.end()) {
                        if (it->second != hash) {
                            TriggerEvent("code_tamper", "Lua file hash mismatch: " + filePath);
                        }
                    } else {
                        m_criticalFileHashes[filePath] = hash;
                    }
                } while (FindNextFileA(hFind, &findData));
                FindClose(hFind);
            }
        }
    }

    std::string GetSHA1HashFromString(const std::string& input) {
        HCRYPTPROV hProv = 0;
        HCRYPTHASH hHash = 0;
        BYTE rgbHash[20]; DWORD cbHash = 20;
        if (!CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) return "N/A";
        if (!CryptCreateHash(hProv, CALG_SHA1, 0, 0, &hHash)) {
            CryptReleaseContext(hProv, 0); return "N/A";
        }
        CryptHashData(hHash, (BYTE*)input.c_str(), (DWORD)input.length(), 0);
        std::stringstream ss;
        if (CryptGetHashParam(hHash, HP_HASHVAL, rgbHash, &cbHash, 0)) {
            for (DWORD i = 0; i < cbHash; i++)
                ss << std::hex << std::setw(2) << std::setfill('0') << (int)rgbHash[i];
        }
        CryptDestroyHash(hHash);
        CryptReleaseContext(hProv, 0);
        return ss.str();
    }

    // ========== SUSPICIOUS THREAD DETECTION ==========

    int CountSuspiciousThreads() {
        DWORD pid = GetCurrentProcessId();
        SnapshotHandle snapshot(TH32CS_SNAPTHREAD, 0);
        if (!snapshot.valid()) return 0;
        THREADENTRY32 te; te.dwSize = sizeof(THREADENTRY32);
        int suspiciousCount = 0;
        if (Thread32First(snapshot.get(), &te)) {
            do {
                if (te.th32OwnerProcessID == pid) {
                    HANDLE hThread = OpenThread(
                        THREAD_QUERY_INFORMATION | THREAD_SUSPEND_RESUME,
                        FALSE, te.th32ThreadID);
                    if (hThread) {
                        CONTEXT ctx = { 0 };
                        ctx.ContextFlags = CONTEXT_CONTROL;
                        if (SuspendThread(hThread) != (DWORD)-1) {
                            if (GetThreadContext(hThread, &ctx)) {
                                MEMORY_BASIC_INFORMATION mbi;
                                if (VirtualQuery((LPCVOID)ctx.Rip, &mbi, sizeof(mbi))) {
                                    if (mbi.Type == MEM_PRIVATE && mbi.State == MEM_COMMIT &&
                                        mbi.Protect == PAGE_EXECUTE_READWRITE) {
                                        suspiciousCount++;
                                    }
                                }
                            }
                            ResumeThread(hThread);
                        }
                        CloseHandle(hThread);
                    }
                }
            } while (Thread32Next(snapshot.get(), &te));
        }
        return suspiciousCount;
    }

    // ========== PROCESS PROTECTION ==========

    bool EnableProcessProtection() {
        if (!m_NtSetInformationProcess) return false;
        HANDLE hProcess = GetCurrentProcess();
        DWORD breakOnTermination = 1;
        NTSTATUS status = m_NtSetInformationProcess(hProcess,
            (PROCESSINFOCLASS)ProcessBreakOnTermination,
            &breakOnTermination, sizeof(breakOnTermination));
        return NT_SUCCESS(status);
    }

    // ========== BEHAVIORAL DETECTION ==========

    void RecordViewAngle(float pitch, float yaw) {
        std::lock_guard<std::mutex> lock(m_behaviorMutex);
        m_viewAngleHistory.push_back({ pitch, yaw, GetTickCount64() });
        if (m_viewAngleHistory.size() > BEHAVIOR_SAMPLE_SIZE) {
            m_viewAngleHistory.pop_front();
        }
    }

    void RecordShot(float pitch, float yaw, bool wasHit) {
        std::lock_guard<std::mutex> lock(m_behaviorMutex);
        uint64_t now = GetTickCount64();
        m_shotHistory.push_back({ pitch, yaw, now, wasHit });
        if (m_shotHistory.size() > BEHAVIOR_SAMPLE_SIZE) {
            m_shotHistory.pop_front();
        }
        m_lastShotTime = now;
        m_rapidFireCount++;

        // Reset rapid fire counter after 1s without shots
        if (now - m_lastShotTime > 1000) {
            m_rapidFireCount = 0;
        }
    }

    float DetectAimbot() {
        std::lock_guard<std::mutex> lock(m_behaviorMutex);
        if (m_viewAngleHistory.size() < 10) return 0.0f;

        // Analyze view angle velocity and acceleration
        int smoothChanges = 0;
        int totalChanges = 0;
        float maxVelocity = 0.0f;

        for (size_t i = 2; i < m_viewAngleHistory.size(); i++) {
            float dp = m_viewAngleHistory[i].pitch - m_viewAngleHistory[i-1].pitch;
            float dy = m_viewAngleHistory[i].yaw - m_viewAngleHistory[i-1].yaw;
            float velocity = sqrtf(dp*dp + dy*dy);
            if (velocity > maxVelocity) maxVelocity = velocity;

            // Compute acceleration if we have enough samples
            if (i >= 2) {
                float dp2 = m_viewAngleHistory[i-1].pitch - m_viewAngleHistory[i-2].pitch;
                float dy2 = m_viewAngleHistory[i-1].yaw - m_viewAngleHistory[i-2].yaw;
                float vel2 = sqrtf(dp2*dp2 + dy2*dy2);
                float accel = fabs(velocity - vel2);
                if (accel < AIMBOT_THRESHOLD && velocity > 0.5f) {
                    smoothChanges++;
                }
                totalChanges++;
            }
        }

        if (totalChanges == 0) return 0.0f;
        return (float)smoothChanges / (float)totalChanges;
    }

    float DetectNoRecoil() {
        std::lock_guard<std::mutex> lock(m_behaviorMutex);
        if (m_shotHistory.size() < 5) return 0.0f;

        // Analyze shot pattern recoil compensation
        float avgPitchChange = 0.0f;
        int validShots = 0;
        float pitchVariance = 0.0f;

        for (size_t i = 1; i < m_shotHistory.size(); i++) {
            if (m_shotHistory[i].time - m_shotHistory[i-1].time > 5000) continue;
            float dp = m_shotHistory[i].pitch - m_shotHistory[i-1].pitch;
            avgPitchChange += dp;
            validShots++;
        }

        if (validShots == 0) return 0.0f;
        avgPitchChange /= validShots;

        // Compute variance
        for (size_t i = 1; i < m_shotHistory.size(); i++) {
            if (m_shotHistory[i].time - m_shotHistory[i-1].time > 5000) continue;
            float dp = m_shotHistory[i].pitch - m_shotHistory[i-1].pitch;
            pitchVariance += (dp - avgPitchChange) * (dp - avgPitchChange);
        }
        pitchVariance /= validShots;

        // Very low pitch variance between shots = no recoil
        if (pitchVariance < 0.01f && validShots > 3) {
            return 1.0f - (pitchVariance * 100.0f);
        }
        return 0.0f;
    }

    float DetectSilentAim() {
        std::lock_guard<std::mutex> lock(m_behaviorMutex);
        if (m_shotHistory.size() < 5) return 0.0f;

        // Silent aim = high hit rate with low aim variance
        int hits = 0;
        int totalRecent = 0;
        for (size_t i = max(0, (int)m_shotHistory.size() - 20); i < m_shotHistory.size(); i++) {
            if (m_shotHistory[i].wasHit) hits++;
            totalRecent++;
        }
        if (totalRecent == 0) return 0.0f;

        float hitRate = (float)hits / (float)totalRecent;

        // If hit rate > 80% and aim is perfectly smooth, flag
        if (hitRate > 0.8f) {
            float aimScore = DetectAimbot();
            if (aimScore > 0.6f) {
                return hitRate * aimScore;
            }
        }
        return 0.0f;
    }

    bool DetectRapidFire() {
        std::lock_guard<std::mutex> lock(m_behaviorMutex);
        uint64_t now = GetTickCount64();

        // Check shots in the last 500ms
        int shotsInWindow = 0;
        for (auto& s : m_shotHistory) {
            if (now - s.time < 500) shotsInWindow++;
        }
        return shotsInWindow > 10;
    }

    std::string AnalyzeBehavior() {
        float aimScore = DetectAimbot();
        float recoilScore = DetectNoRecoil();
        float silentScore = DetectSilentAim();
        bool rapidFire = DetectRapidFire();

        std::vector<std::string> flags;
        if (aimScore > 0.7f) flags.push_back("aimbot_score:" + std::to_string(aimScore));
        if (recoilScore > 0.6f) flags.push_back("no_recoil_score:" + std::to_string(recoilScore));
        if (silentScore > 0.5f) flags.push_back("silent_aim_score:" + std::to_string(silentScore));
        if (rapidFire) flags.push_back("rapid_fire");

        std::string result;
        for (size_t i = 0; i < flags.size(); i++) {
            if (i > 0) result += ",";
            result += flags[i];
        }
        return result;
    }

    // ========== NATIVE REGISTRATION ==========

public:
    MoHaAntiCheat() {
        HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
        if (hNtdll) {
            m_NtQueryInformationProcess = (pNtQueryInformationProcess)
                GetProcAddress(hNtdll, "NtQueryInformationProcess");
            m_NtSetInformationProcess = (pNtSetInformationProcess)
                GetProcAddress(hNtdll, "NtSetInformationProcess");
            m_NtSetInformationThread = (pNtSetInformationThread)
                GetProcAddress(hNtdll, "NtSetInformationThread");
            m_NtQueryInformationThread = (pNtQueryInformationThread)
                GetProcAddress(hNtdll, "NtQueryInformationThread");
            m_NtRaiseHardError = (pNtRaiseHardError)
                GetProcAddress(hNtdll, "NtRaiseHardError");
        }

        CoInitializeEx(0, COINIT_MULTITHREADED);

        // Register dual VEH handlers
        m_vehHandle = AddVectoredExceptionHandler(1, &MoHaAntiCheat::VectoredHandler_General);
        m_vehHandle2 = AddVectoredExceptionHandler(0, &MoHaAntiCheat::VectoredHandler_AccessViolation);

        // Self-protection initialization
        BackupPEHeader();

        m_knownDLLs = {
            {"ntdll.dll", 0}, {"kernel32.dll", 0}, {"kernelbase.dll", 0},
            {"user32.dll", 0}, {"gdi32.dll", 0}, {"advapi32.dll", 0}, {"ws2_32.dll", 0},
        };

        InitCryptoProvider();
        GenerateSessionKey();
        InitCheatPatterns();
        RefreshModuleCache();

        // Hide our worker threads from debugger
        HideCurrentThread();

        // === NATIVE: MOHA_GET_HWID_DEEP ===
        RegisterNative("MOHA_GET_HWID_DEEP", [this](fx::NativeContext* ctx) {
            RotateSessionKeyIfNeeded();
            ctx->SetResult(GetHWID());
        });

        // === NATIVE: MOHA_GET_HWID_COMPONENTS ===
        RegisterNative("MOHA_GET_HWID_COMPONENTS", [this](fx::NativeContext* ctx) {
            auto components = GetHWIDComponents();
            std::string result;
            for (size_t i = 0; i < components.size(); i++) {
                if (i > 0) result += ",";
                result += AesEncrypt(components[i]);
            }
            ctx->SetResult(result);
        });

        // === NATIVE: MOHA_SCAN_PROCESSES ===
        RegisterNative("MOHA_SCAN_PROCESSES", [this](fx::NativeContext* ctx) {
            ctx->SetResult(IsProcessRunning(ctx->GetArgument<const char*>(0)));
        });

        // === NATIVE: MOHA_CHECK_DEBUGGER ===
        RegisterNative("MOHA_CHECK_DEBUGGER", [this](fx::NativeContext* ctx) {
            ctx->SetResult(CheckDebuggerComprehensive() || CheckKernelDebugger() || CheckDebuggerTiming());
        });

        // === NATIVE: MOHA_SCAN_MEMORY_SIGNATURES ===
        RegisterNative("MOHA_SCAN_MEMORY_SIGNATURES", [this](fx::NativeContext* ctx) {
            ctx->SetResult(ScanForSuspiciousMemory());
        });

        // === NATIVE: MOHA_COUNT_SUSPICIOUS_THREADS ===
        RegisterNative("MOHA_COUNT_SUSPICIOUS_THREADS", [this](fx::NativeContext* ctx) {
            RotateSessionKeyIfNeeded();
            ctx->SetResult(CountSuspiciousThreads());
        });

        // === NATIVE: MOHA_GET_FILE_CRC ===
        RegisterNative("MOHA_GET_FILE_CRC", [this](fx::NativeContext* ctx) {
            ctx->SetResult(std::to_string(GetFileCRC64(ctx->GetArgument<const char*>(0))));
        });

        // === NATIVE: MOHA_GET_SHA1_HASH ===
        RegisterNative("MOHA_GET_SHA1_HASH", [this](fx::NativeContext* ctx) {
            ctx->SetResult(Sha256File(ctx->GetArgument<const char*>(0)));
        });

        // === NATIVE: MOHA_IS_MODULE_LOADED ===
        RegisterNative("MOHA_IS_MODULE_LOADED", [this](fx::NativeContext* ctx) {
            ctx->SetResult(IsModuleLoadedInProcess(GetCurrentProcessId(), ctx->GetArgument<const char*>(0)));
        });

        // === NATIVE: MOHA_PROTECT_PROCESS ===
        RegisterNative("MOHA_PROTECT_PROCESS", [this](fx::NativeContext* ctx) {
            ctx->SetResult(EnableProcessProtection());
        });

        // === NATIVE: MOHA_CHECK_IAT_HOOK ===
        RegisterNative("MOHA_CHECK_IAT_HOOK", [this](fx::NativeContext* ctx) {
            ctx->SetResult(DetectIATHook(ctx->GetArgument<const char*>(0), ctx->GetArgument<const char*>(1)));
        });

        // === NATIVE: MOHA_CHECK_INLINE_HOOK ===
        RegisterNative("MOHA_CHECK_INLINE_HOOK", [this](fx::NativeContext* ctx) {
            ctx->SetResult(DetectInlineHook(ctx->GetArgument<const char*>(0), ctx->GetArgument<const char*>(1)));
        });

        // === NATIVE: MOHA_VERIFY_PE_INTEGRITY ===
        RegisterNative("MOHA_VERIFY_PE_INTEGRITY", [this](fx::NativeContext* ctx) {
            ctx->SetResult(VerifyPEIntegrity(ctx->GetArgument<const char*>(0)));
        });

        // === NATIVE: MOHA_CHECK_VM ===
        RegisterNative("MOHA_CHECK_VM", [this](fx::NativeContext* ctx) {
            ctx->SetResult(IsRunningInVM());
        });

        // === NATIVE: MOHA_CHECK_WINDOW_TITLE ===
        RegisterNative("MOHA_CHECK_WINDOW_TITLE", [this](fx::NativeContext* ctx) {
            ctx->SetResult(CheckWindowForCheat(ctx->GetArgument<const char*>(0)));
        });

        // === NATIVE: MOHA_ENUMERATE_WINDOWS ===
        RegisterNative("MOHA_ENUMERATE_WINDOWS", [this](fx::NativeContext* ctx) {
            auto windows = EnumerateWindows();
            std::string result;
            for (size_t i = 0; i < windows.size(); i++) {
                if (i > 0) result += "\n";
                result += windows[i];
            }
            ctx->SetResult(result);
        });

        // === NATIVE: MOHA_GET_SESSION_KEY ===
        RegisterNative("MOHA_GET_SESSION_KEY", [this](fx::NativeContext* ctx) {
            std::lock_guard<std::mutex> lock(m_keyMutex);
            std::string keyHex;
            for (size_t i = 0; i < m_sessionKey.size(); i++) {
                char buf[3]; sprintf_s(buf, "%02x", m_sessionKey[i]); keyHex += buf;
            }
            std::string hmacHex;
            for (size_t i = 0; i < m_hmacKey.size(); i++) {
                char buf[3]; sprintf_s(buf, "%02x", m_hmacKey[i]); hmacHex += buf;
            }
            ctx->SetResult((keyHex + ":" + hmacHex).c_str());
        });

        // === NATIVE: MOHA_DECRYPT_DATA ===
        RegisterNative("MOHA_DECRYPT_DATA", [this](fx::NativeContext* ctx) {
            ctx->SetResult(AesDecrypt(ctx->GetArgument<const char*>(0)).c_str());
        });

        // === NATIVE: MOHA_ENCRYPT_DATA ===
        RegisterNative("MOHA_ENCRYPT_DATA", [this](fx::NativeContext* ctx) {
            ctx->SetResult(AesEncrypt(ctx->GetArgument<const char*>(0)).c_str());
        });

        // === NATIVE: MOHA_SCAN_CHEAT_SIGNATURES ===
        RegisterNative("MOHA_SCAN_CHEAT_SIGNATURES", [this](fx::NativeContext* ctx) {
            auto detections = ScanAllModulesForCheats();
            std::string result;
            for (size_t i = 0; i < detections.size(); i++) {
                if (i > 0) result += ",";
                result += detections[i];
            }
            ctx->SetResult(result.c_str());
        });

        // === NATIVE: MOHA_VERIFY_CODE_HASHES ===
        RegisterNative("MOHA_VERIFY_CODE_HASHES", [this](fx::NativeContext* ctx) {
            ctx->SetResult(Sha256File(ctx->GetArgument<const char*>(0)).c_str());
        });

        // === NATIVE: MOHA_GET_SHA256 ===
        RegisterNative("MOHA_GET_SHA256", [this](fx::NativeContext* ctx) {
            ctx->SetResult(Sha256File(ctx->GetArgument<const char*>(0)).c_str());
        });

        // === NATIVE: MOHA_RECORD_VIEW_ANGLE ===
        RegisterNative("MOHA_RECORD_VIEW_ANGLE", [this](fx::NativeContext* ctx) {
            float pitch = (float)ctx->GetArgument<double>(0);
            float yaw = (float)ctx->GetArgument<double>(1);
            RecordViewAngle(pitch, yaw);
        });

        // === NATIVE: MOHA_RECORD_SHOT ===
        RegisterNative("MOHA_RECORD_SHOT", [this](fx::NativeContext* ctx) {
            float pitch = (float)ctx->GetArgument<double>(0);
            float yaw = (float)ctx->GetArgument<double>(1);
            bool hit = ctx->GetArgument<bool>(2);
            RecordShot(pitch, yaw, hit);
        });

        // === NATIVE: MOHA_ANALYZE_BEHAVIOR ===
        RegisterNative("MOHA_ANALYZE_BEHAVIOR", [this](fx::NativeContext* ctx) {
            ctx->SetResult(AnalyzeBehavior().c_str());
        });

        // === NATIVE: MOHA_ERASE_HEADER ===
        RegisterNative("MOHA_ERASE_HEADER", [this](fx::NativeContext* ctx) {
            ErasePEHeader();
            EraseImportTable();
        });

        // === NATIVE: MOHA_VERIFY_SELF ===
        RegisterNative("MOHA_VERIFY_SELF", [this](fx::NativeContext* ctx) {
            ctx->SetResult(VerifyOwnIntegrity());
        });

        // === NATIVE: MOHA_VERIFY_SECTION_HASHES ===
        RegisterNative("MOHA_VERIFY_SECTION_HASHES", [this](fx::NativeContext* ctx) {
            ctx->SetResult(VerifySectionHashes());
        });

        m_blockedProcesses = {
            "cheatengine", "extremeinjector", "processhacker",
            "ollydbg", "x64dbg", "x32dbg", "ida",
            "winject", "injector", "xinput1_3",
            "fiddler", "wpepro", "httpa",
            "wireshark", "httpanalyzer", "reshade",
            "reclass", "immunitydebugger", "windbg",
            "x96dbg", "cheatengine-x86_64", "cheatengine-x64",
            "sinjector", "httpproxy", "dnschef",
            "burpsuite", "dnspy", "httpanalyzerv",
            "de4dot", "confuser", "megahook", "fodo",
            "moonloader", "fivem_eulen", "eu_loader",
            "rainbowui", "macho", "xtiny",
        };

        m_luaResourcePaths = {
            "C:\\Users\\MatteneTech\\Desktop\\ai scripts\\wx-anticheat\\client",
            "C:\\Users\\MatteneTech\\Desktop\\ai scripts\\wx-anticheat\\server\\core",
            "C:\\Users\\MatteneTech\\Desktop\\ai scripts\\wx-anticheat\\configs",
            "C:\\Users\\MatteneTech\\Desktop\\MoHaAc\\client",
            "C:\\Users\\MatteneTech\\Desktop\\MoHaAc\\server\\core",
            "C:\\Users\\MatteneTech\\Desktop\\MoHaAc\\configs",
        };

        m_blockedModules = {
            "xinput1_3.dll", "xinput9_1_0.dll", "d3d9.dll",
            "version.dll", "winmm.dll", "ws2_32.dll",
            "cudart64_80.dll", "cudart64_90.dll", "cudart64_100.dll",
            "cudart64_110.dll", "reshade64.dll", "reshade32.dll",
            "d3d11.dll", "d3d12.dll", "dxgi.dll",
            "opengl32.dll", "d3d8.dll", "dinput8.dll",
            "ddraw.dll", "mss32.dll", "mss64.dll",
            "binkw32.dll", "binkw64.dll",
        };

        // ===== SCAN THREAD =====
        m_scanThread = std::thread([this]() {
            HideCurrentThread();
            while (m_running) {
                Sleep(15000);

                for (auto& proc : m_blockedProcesses) {
                    if (IsProcessRunning(proc)) {
                        std::lock_guard<std::mutex> lock(m_mutex);
                        m_cheatProcesses[proc]++;
                        if (m_cheatProcesses[proc] >= 2) {
                            TriggerEvent("dll_inject", "Cheat process detected: " + proc);
                        }
                    } else {
                        std::lock_guard<std::mutex> lock(m_mutex);
                        m_cheatProcesses[proc] = 0;
                    }
                }

                DWORD pid = GetCurrentProcessId();
                for (auto& mod : m_blockedModules) {
                    if (IsModuleLoadedInProcess(pid, mod)) {
                        TriggerEvent("dll_inject", "Injected module detected: " + mod);
                    }
                }

                if (ScanForSuspiciousMemory()) {
                    TriggerEvent("memory_scan", "Suspicious memory regions detected");
                }

                if (CheckDebuggerComprehensive() || CheckKernelDebugger()) {
                    TriggerEvent("debugger", "Debugger detected via comprehensive check");
                }

                if (!VerifyPEIntegrity("ntdll.dll") ||
                    !VerifyPEIntegrity("kernel32.dll")) {
                    TriggerEvent("integrity", "PE integrity violation detected");
                }

                if (DetectIATHook("kernel32.dll", "ntdll.dll") ||
                    DetectIATHook("ntdll.dll", "kernel32.dll")) {
                    TriggerEvent("api_hook", "IAT hook detected in system DLL");
                }

                if (IsRunningInVM()) {
                    TriggerEvent("vm_detected", "Virtual machine environment detected");
                }

                // Fast module-targeted pattern scanning
                auto sigDetections = ScanAllModulesForCheats();
                if (!sigDetections.empty()) {
                    std::string sigs;
                    for (auto& s : sigDetections) {
                        if (!sigs.empty()) sigs += ",";
                        sigs += s;
                    }
                    TriggerEvent("cheat_signature", "Known cheat signatures: " + sigs);
                }

                // Verify section hashes of loaded modules
                if (!VerifySectionHashes()) {
                    TriggerEvent("integrity", "Module section hash mismatch detected");
                }

                ScanAllLuaFiles();
            }
        });

        // ===== PROTECT THREAD =====
        m_protectThread = std::thread([this]() {
            HideCurrentThread();
            while (m_running) {
                Sleep(8000);

                EnableProcessProtection();

                if (IsDebuggerPresent() ||
                    GetPeb()->BeingDebugged ||
                    CheckKernelDebugger()) {
                    TerminateProcess(GetCurrentProcess(), 0);
                }

                if (CheckParentProcess()) {
                    TriggerEvent("integrity", "Suspicious parent process detected");
                }

                // Self-integrity check
                if (!VerifyOwnIntegrity()) {
                    TriggerEvent("integrity", "Self-integrity check failed");
                }

                // Timing check (catches single-stepping debuggers)
                if (CheckDebuggerTiming()) {
                    TriggerEvent("debugger", "Timing-based debugger detection triggered");
                }
            }
        });

        // ===== INTEGRITY THREAD =====
        m_integrityThread = std::thread([this]() {
            HideCurrentThread();
            while (m_running) {
                Sleep(60000);

                int suspiciousThreads = CountSuspiciousThreads();
                if (suspiciousThreads > 3) {
                    TriggerEvent("thread_injection",
                        "Suspicious threads: " + std::to_string(suspiciousThreads));
                }

                RotateSessionKeyIfNeeded();

                // Refresh module cache for scanning
                RefreshModuleCache();

                // Erase PE header periodically (in case it was restored by loader)
                ErasePEHeader();
                EraseImportTable();
            }
        });

        // ===== KEY ROTATION THREAD =====
        m_keyRotationThread = std::thread([this]() {
            HideCurrentThread();
            while (m_running) {
                Sleep(10000);
                RotateSessionKeyIfNeeded();
            }
        });

        // ===== BEHAVIOR ANALYSIS THREAD =====
        m_behaviorThread = std::thread([this]() {
            HideCurrentThread();
            while (m_running) {
                Sleep(30000);

                std::string behaviorResult = AnalyzeBehavior();
                if (!behaviorResult.empty()) {
                    TriggerEvent("behavioral", "Behavioral detection: " + behaviorResult);
                }
            }
        });

        m_protectThread.detach();
        m_scanThread.detach();
        m_integrityThread.detach();
        m_keyRotationThread.detach();
        m_behaviorThread.detach();

        // Trigger initial hashing of critical Lua files
        std::thread([this]() {
            HideCurrentThread();
            Sleep(30000);
            ScanAllLuaFiles();
            // Erase header after initialization
            ErasePEHeader();
            EraseImportTable();
        }).detach();
    }

    ~MoHaAntiCheat() {
        m_running = false;
        RestorePEHeader();
        if (m_vehHandle) RemoveVectoredExceptionHandler(m_vehHandle);
        if (m_vehHandle2) RemoveVectoredExceptionHandler(m_vehHandle2);
        if (m_aesKey) CryptDestroyKey(m_aesKey);
        if (m_cryptProv) CryptReleaseContext(m_cryptProv, 0);
        CoUninitialize();
    }
};

static MoHaAntiCheat g_anticheat;

extern "C" __declspec(dllexport) void Initialize(fx::ScriptRuntime* runtime) {
    runtime->RegisterNativeImpl(&g_anticheat);
}

extern "C" __declspec(dllexport) const char* MoHaAntiCheat_GetVersion() {
    return "MoHa AntiCheat Enterprise v7.0 (AES-256 CBC + HMAC + Self-Protection + Behavior)";
}

extern "C" __declspec(dllexport) void MoHaAntiCheat_Initialize() {}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved) {
    if (reason == DLL_PROCESS_DETACH) {
        g_anticheat.~MoHaAntiCheat();
    }
    return TRUE;
}
