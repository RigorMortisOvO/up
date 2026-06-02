#ifndef UTILS_H_
#define UTILS_H_
#include <iostream>
#include <sys/stat.h>
#include <sys/types.h>
#include "dirent.h"
#include <vector>
#include <string>
#include <cstring>
#include <opencv2/opencv.hpp>
#include <algorithm>


static bool GetFileNames(const std::string &path, std::vector<std::string> &filenames) {
    DIR *pDir;
    struct dirent *pDirent;
    if (!(pDir = opendir(path.c_str()))) {
        std::cerr << "Current folder doesn't exist!" << std::endl;
        return false;
    }
    while ((pDirent = readdir (pDir)) != nullptr) {
        if (strcmp(pDirent ->d_name, ".") != 0 || strcmp(pDirent ->d_name, "..") !=0) {
            filenames.push_back(pDirent ->d_name);
        }
    }
    closedir(pDir);
    std::sort(filenames.begin(), filenames.end());
    return true;
}

static bool FileExist(const std::string &path) {
    struct stat file_status{};
    if ((stat(path.c_str(), &file_status) == 0) && (file_status.st_mode & S_IFMT)) {
        return true;
    }
    return false;
}

static void ConcatenateFolderAndFileNameBase(const std::string &folder, const std::string &file_name,
                                             std::string *path) {
    *path = folder;
    if(path->back() != '/'){*path += '/';}
    *path = *path + file_name;
}

static std::string ConcatenateFolderAndFileName(
    const std::string& folder, const std::string& file_name) {
    std::string path;
    ConcatenateFolderAndFileNameBase(folder, file_name, &path);
    return path;
}

#endif // UTILS_H_
