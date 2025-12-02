/**
 *@description: 
 *@author: kerwincui
 *@copyright:FastBee All rights reserved.
 *@date: 2025-12-02 17:33:09
 */

#include "utils/FileUtils.h"
#include "utils/StringUtils.h"
#include "utils/TimeUtils.h"

bool FileUtils::fsInitialized = false;

bool FileUtils::initialize(bool formatIfFailed) {
    if (!LittleFS.begin(formatIfFailed)) {
        return false;
    }
    fsInitialized = true;
    return true;
}

bool FileUtils::exists(const String& path) {
    if (!fsInitialized) return false;
    return LittleFS.exists(path);
}

bool FileUtils::isDirectory(const String& path) {
    if (!fsInitialized) return false;
    File file = LittleFS.open(path);
    if (!file) return false;
    
    bool isDir = file.isDirectory();
    file.close();
    return isDir;
}

size_t FileUtils::getFileSize(const String& path) {
    if (!fsInitialized) return 0;
    File file = LittleFS.open(path);
    if (!file || file.isDirectory()) {
        return 0;
    }
    
    size_t size = file.size();
    file.close();
    return size;
}

time_t FileUtils::getModifiedTime(const String& path) {
    // LittleFS不支持修改时间，返回0
    return 0;
}

String FileUtils::readFile(const String& path) {
    if (!fsInitialized) return "";
    File file = LittleFS.open(path);
    if (!file || file.isDirectory()) {
        return "";
    }
    
    String content = file.readString();
    file.close();
    return content;
}

size_t FileUtils::readFileToBuffer(const String& path, uint8_t* buffer, size_t bufferSize) {
    if (!fsInitialized) return 0;
    File file = LittleFS.open(path);
    if (!file || file.isDirectory()) {
        return 0;
    }
    
    size_t bytesRead = file.read(buffer, bufferSize);
    file.close();
    return bytesRead;
}

bool FileUtils::writeFile(const String& path, const String& content, bool append) {
    if (!fsInitialized) return false;
    File file = LittleFS.open(path, append ? FILE_APPEND : FILE_WRITE);
    if (!file) {
        return false;
    }
    
    size_t bytesWritten = file.print(content);
    file.close();
    return bytesWritten == content.length();
}

bool FileUtils::writeFileFromBuffer(const String& path, const uint8_t* buffer, size_t size, bool append) {
    if (!fsInitialized) return false;
    File file = LittleFS.open(path, append ? FILE_APPEND : FILE_WRITE);
    if (!file) {
        return false;
    }
    
    size_t bytesWritten = file.write(buffer, size);
    file.close();
    return bytesWritten == size;
}

bool FileUtils::deleteFile(const String& path) {
    if (!fsInitialized) return false;
    return LittleFS.remove(path);
}

bool FileUtils::renameFile(const String& oldPath, const String& newPath) {
    if (!fsInitialized) return false;
    return LittleFS.rename(oldPath, newPath);
}

bool FileUtils::copyFile(const String& sourcePath, const String& destPath) {
    if (!fsInitialized) return false;
    File sourceFile = LittleFS.open(sourcePath);
    if (!sourceFile || sourceFile.isDirectory()) {
        return false;
    }
    
    File destFile = LittleFS.open(destPath, FILE_WRITE);
    if (!destFile) {
        sourceFile.close();
        return false;
    }
    
    size_t bufferSize = 512;
    uint8_t* buffer = new uint8_t[bufferSize];
    
    while (sourceFile.available()) {
        size_t bytesRead = sourceFile.read(buffer, bufferSize);
        if (bytesRead > 0) {
            destFile.write(buffer, bytesRead);
        }
    }
    
    delete[] buffer;
    sourceFile.close();
    destFile.close();
    
    return true;
}

bool FileUtils::moveFile(const String& sourcePath, const String& destPath) {
    if (!fsInitialized) return false;
    if (copyFile(sourcePath, destPath)) {
        return deleteFile(sourcePath);
    }
    return false;
}

bool FileUtils::createDirectory(const String& path) {
    // LittleFS不支持目录创建，所有文件都在根目录
    return true;
}

bool FileUtils::createDirectories(const String& path) {
    // LittleFS不支持多级目录
    return true;
}

bool FileUtils::deleteDirectory(const String& path) {
    // LittleFS不支持目录删除
    return false;
}

std::vector<FileInfo> FileUtils::listDirectory(const String& path, bool recursive) {
    std::vector<FileInfo> result;
    
    if (!fsInitialized) return result;
    
    File root = LittleFS.open(path);
    if (!root || !root.isDirectory()) {
        return result;
    }
    
    File file = root.openNextFile();
    while (file) {
        FileInfo info;
        info.name = String(file.name());
        info.path = String(file.name());
        info.size = file.size();
        info.isDirectory = file.isDirectory();
        info.modifiedTime = getModifiedTime(info.path);
        
        result.push_back(info);
        file = root.openNextFile();
    }
    
    root.close();
    return result;
}

std::vector<FileInfo> FileUtils::findFiles(const String& directory, const String& pattern, bool recursive) {
    std::vector<FileInfo> allFiles = listDirectory(directory, recursive);
    std::vector<FileInfo> result;
    
    for (const auto& file : allFiles) {
        if (StringUtils::contains(file.name, pattern)) {
            result.push_back(file);
        }
    }
    
    return result;
}

FileInfo FileUtils::getFileInfo(const String& path) {
    FileInfo info;
    info.path = path;
    info.name = getFileName(path);
    
    if (fsInitialized) {
        File file = LittleFS.open(path);
        if (file) {
            info.size = file.size();
            info.isDirectory = file.isDirectory();
            info.modifiedTime = getModifiedTime(path);
            file.close();
        }
    }
    
    return info;
}

size_t FileUtils::getDirectorySize(const String& path) {
    if (!fsInitialized) return 0;
    
    std::vector<FileInfo> files = listDirectory(path, true);
    size_t totalSize = 0;
    
    for (const auto& file : files) {
        if (!file.isDirectory) {
            totalSize += file.size;
        }
    }
    
    return totalSize;
}

size_t FileUtils::getFreeSpace() {
    if (!fsInitialized) return 0;
    return LittleFS.totalBytes() - LittleFS.usedBytes();
}

size_t FileUtils::getTotalSpace() {
    if (!fsInitialized) return 0;
    return LittleFS.totalBytes();
}

float FileUtils::getSpaceUsage() {
    if (!fsInitialized) return 0.0f;
    return (float)LittleFS.usedBytes() / LittleFS.totalBytes();
}

String FileUtils::backupFile(const String& sourcePath, const String& backupDir) {
    if (!fsInitialized || !exists(sourcePath)) {
        return "";
    }
    
    // 创建备份文件名：原文件名_时间戳.bak
    String timestamp = TimeUtils::formatCurrentTime(TimeUtils::HUMAN_READABLE);
    timestamp.replace(" ", "_");
    timestamp.replace(":", "-");
    
    String backupFileName = getFileName(sourcePath) + "_" + timestamp + ".bak";
    String backupPath = joinPath(backupDir, backupFileName);
    
    if (copyFile(sourcePath, backupPath)) {
        return backupPath;
    }
    
    return "";
}

bool FileUtils::restoreBackup(const String& backupPath, const String& restorePath) {
    if (!fsInitialized) return false;
    return copyFile(backupPath, restorePath);
}

int FileUtils::cleanupOldBackups(const String& backupDir, int keepCount) {
    if (!fsInitialized) return 0;
    
    std::vector<FileInfo> backups = listDirectory(backupDir);
    
    // 按修改时间排序（最新的在前）
    std::sort(backups.begin(), backups.end(), 
              [](const FileInfo& a, const FileInfo& b) {
                  return a.modifiedTime > b.modifiedTime;
              });
    
    int deletedCount = 0;
    for (size_t i = keepCount; i < backups.size(); i++) {
        if (deleteFile(backups[i].path)) {
            deletedCount++;
        }
    }
    
    return deletedCount;
}

String FileUtils::calculateFileHash(const String& path) {
    if (!fsInitialized) return "";
    String content = readFile(path);
    return StringUtils::md5(content);
}

bool FileUtils::verifyFileIntegrity(const String& path, const String& expectedHash) {
    if (!fsInitialized) return false;
    String actualHash = calculateFileHash(path);
    return actualHash == expectedHash;
}

bool FileUtils::appendToFile(const String& path, const String& content) {
    if (!fsInitialized) return false;
    return writeFile(path, content, true);
}

std::vector<String> FileUtils::readLines(const String& path) {
    if (!fsInitialized) return {};
    String content = readFile(path);
    return StringUtils::split(content, '\n');
}

bool FileUtils::writeLines(const String& path, const std::vector<String>& lines) {
    if (!fsInitialized) return false;
    String content = StringUtils::join(lines, "\n");
    return writeFile(path, content);
}

String FileUtils::createTempFile(const String& prefix, const String& content) {
    if (!fsInitialized) return "";
    String tempPath = joinPath("/temp", prefix + String(millis()) + ".tmp");
    
    if (writeFile(tempPath, content)) {
        return tempPath;
    }
    
    return "";
}

int FileUtils::cleanupTempFiles(const String& tempDir, time_t olderThan) {
    if (!fsInitialized) return 0;
    
    std::vector<FileInfo> tempFiles = listDirectory(tempDir);
    int deletedCount = 0;
    
    for (const auto& file : tempFiles) {
        if (olderThan == 0 || file.modifiedTime < olderThan) {
            if (deleteFile(file.path)) {
                deletedCount++;
            }
        }
    }
    
    return deletedCount;
}

String FileUtils::getFileExtension(const String& path) {
    int dotIndex = path.lastIndexOf('.');
    if (dotIndex == -1) return "";
    
    return path.substring(dotIndex + 1);
}

String FileUtils::getFileName(const String& path) {
    int slashIndex = path.lastIndexOf('/');
    if (slashIndex == -1) return path;
    
    return path.substring(slashIndex + 1);
}

String FileUtils::getDirectoryPath(const String& path) {
    int slashIndex = path.lastIndexOf('/');
    if (slashIndex == -1) return "/";
    
    return path.substring(0, slashIndex);
}

String FileUtils::joinPath(const String& base, const String& part) {
    if (base.endsWith("/")) {
        return base + part;
    } else {
        return base + "/" + part;
    }
}

String FileUtils::normalizePath(const String& path) {
    String normalized = path;
    
    // 替换多个斜杠为单个斜杠
    while (normalized.indexOf("//") != -1) {
        normalized.replace("//", "/");
    }
    
    // 去除末尾斜杠（除非是根目录）
    if (normalized.length() > 1 && normalized.endsWith("/")) {
        normalized = normalized.substring(0, normalized.length() - 1);
    }
    
    return normalized;
}