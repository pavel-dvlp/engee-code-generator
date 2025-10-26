#include <iostream>
#include <zip.h>
#include "read-zip.hpp"

using namespace std;

// internal 
char* read_file(zip* archive, const char* fileNameInZip);

char* readOneFileFromZip(const char* archiveName, const char* fileNameInZip) {
    int err;
    zip* archive = zip_open(archiveName, 0, &err);
    
    if (archive == NULL) {
        char errstr[1024];
        zip_error_to_str(errstr, sizeof(errstr), err, errno);
        std::cerr << "Error opening ZIP archive: " << errstr << std::endl;
        return nullptr;
    }

    char* res = read_file(archive, fileNameInZip);
    
    zip_close(archive);
    
    return res;
}

char* read_file(zip* archive, const char* fileNameInZip) {
    
    int fileIndex = zip_name_locate(archive, fileNameInZip, 0);
    if (fileIndex < 0) {
        std::cerr << "File '" << fileNameInZip << "' not found in archive." << std::endl;
        return nullptr;
    }

    zip_stat_t sb;
    if (zip_stat(archive, fileNameInZip, ZIP_FL_UNCHANGED | ZIP_FL_ENC_GUESS, &sb) == -1) {
        std::cerr << "Error getting stat for file: " << fileNameInZip << std::endl;
        return nullptr;
    }

    if (sb.valid & ZIP_STAT_SIZE) { // Check if the size field is valid
        // std::cout << "Uncompressed size of " << fileNameInZip << ": " << sb.size << " bytes" << std::endl;
    } else {
        std::cout << "Uncompressed size not available for " << fileNameInZip << std::endl;
        return nullptr;
    }

    zip_file* fileInArchive = zip_fopen_index(archive, fileIndex, 0);
    if (fileInArchive == NULL) {
        std::cerr << "Error opening file '" << fileNameInZip << "' inside archive." << std::endl;
        return nullptr;
    }

    char* buffer = new char[sb.size + 1]; // A buffer to store read data
    char* end = buffer + sb.size;
    char* pos = buffer;
    zip_int64_t bytesRead;
    while ((bytesRead = zip_fread(fileInArchive, pos, end-pos)) > 0) {
        // Process the data in 'buffer' (e.g., print it, store it)
        // std::cout.write(buffer, bytesRead);
        pos += bytesRead;
    }

    if (bytesRead < 0) {
        std::cerr << "Error reading from file in archive." << std::endl;
        return nullptr;
    }
    return buffer;
}
