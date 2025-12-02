#ifndef FILEUTILS_H
#define FILEUTILS_H

#include <vector>
#include <Arduino.h>
#include <LittleFS.h>

struct FileInfo {
    String name;
    String path;
    size_t size;
    bool isDirectory;
    time_t modifiedTime;
};

class FileUtils {
public:
    // 禁止实例化，所有方法都是静态的
    FileUtils() = delete;
    FileUtils(const FileUtils&) = delete;
    FileUtils& operator=(const FileUtils&) = delete;
    
    // 初始化文件系统
    static bool initialize(bool formatIfFailed = true);
    
    // 文件系统状态
    static bool isInitialized() { return fsInitialized; }
    
    // 基本文件操作
    static bool exists(const String& path);
    static bool isDirectory(const String& path);
    static size_t getFileSize(const String& path);
    static time_t getModifiedTime(const String& path);
    
    // 文件读写
    static String readFile(const String& path);
    static size_t readFileToBuffer(const String& path, uint8_t* buffer, size_t bufferSize);
    static bool writeFile(const String& path, const String& content, bool append = false);
    static bool writeFileFromBuffer(const String& path, const uint8_t* buffer, size_t size, bool append = false);
    
    // 文件管理
    static bool deleteFile(const String& path);
    static bool renameFile(const String& oldPath, const String& newPath);
    static bool copyFile(const String& sourcePath, const String& destPath);
    static bool moveFile(const String& sourcePath, const String& destPath);
    
    // 目录操作
    static bool createDirectory(const String& path);
    static bool createDirectories(const String& path);
    static bool deleteDirectory(const String& path);
    static std::vector<FileInfo> listDirectory(const String& path, bool recursive = false);
    
    // 文件查找
    static std::vector<FileInfo> findFiles(const String& directory, const String& pattern, bool recursive = false);
    
    // 文件信息
    static FileInfo getFileInfo(const String& path);
    static size_t getDirectorySize(const String& path);
    
    // 存储空间信息
    static size_t getFreeSpace();
    static size_t getTotalSpace();
    static float getSpaceUsage();
    
    // 备份管理
    static String backupFile(const String& sourcePath, const String& backupDir);
    static bool restoreBackup(const String& backupPath, const String& restorePath);
    static int cleanupOldBackups(const String& backupDir, int keepCount);
    
    // 文件完整性
    static String calculateFileHash(const String& path);
    static bool verifyFileIntegrity(const String& path, const String& expectedHash);
    
    // 文本文件操作
    static bool appendToFile(const String& path, const String& content);
    static std::vector<String> readLines(const String& path);
    static bool writeLines(const String& path, const std::vector<String>& lines);
    
    // 临时文件管理
    static String createTempFile(const String& prefix, const String& content = "");
    static int cleanupTempFiles(const String& tempDir, time_t olderThan = 0);
    
    // 路径操作
    static String getFileExtension(const String& path);
    static String getFileName(const String& path);
    static String getDirectoryPath(const String& path);
    static String joinPath(const String& base, const String& part);
    static String normalizePath(const String& path);
    
private:
    static bool fsInitialized;
};

#endif