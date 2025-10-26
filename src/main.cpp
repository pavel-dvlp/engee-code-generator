#include <iostream>
#include <zip.h>
#include <json-c/json.h>

using namespace std;

int main(int argc, char *argv[]){
    if (argc <= 1) {
        std::cout << "provide file name" << std::endl;
        return 1;
    }

    const char* zipFileName = argv[1]; // Replace with your ZIP file name
    int err;

    // // Open the ZIP archive
    std::cout << "open zip file: " << zipFileName << std::endl;
    zip* archive = zip_open(zipFileName, 0, &err);

    if (archive == NULL) {
        char errstr[1024];
        zip_error_to_str(errstr, sizeof(errstr), err, errno);
        std::cerr << "Error opening ZIP archive: " << errstr << std::endl;
        return 1;
    }

    std::cout << "Successfully opened ZIP archive: " << zipFileName << std::endl;
    std::cout << "Files in archive:" << std::endl;

    const char* fileNameInZip = "root.json";
    
    int fileIndex = zip_name_locate(archive, fileNameInZip, 0);
    if (fileIndex < 0) {
        std::cerr << "File '" << fileNameInZip << "' not found in archive." << std::endl;
        zip_close(archive);
        return 1;
    }

    zip_stat_t sb;
    if (zip_stat(archive, fileNameInZip, ZIP_FL_UNCHANGED | ZIP_FL_ENC_GUESS, &sb) == -1) {
        std::cerr << "Error getting stat for file: " << fileNameInZip << std::endl;
        zip_close(archive);
        return 1;
    }

    if (sb.valid & ZIP_STAT_SIZE) { // Check if the size field is valid
        std::cout << "Uncompressed size of " << fileNameInZip << ": " << sb.size << " bytes" << std::endl;
    } else {
        std::cout << "Uncompressed size not available for " << fileNameInZip << std::endl;
    }

    zip_file* fileInArchive = zip_fopen_index(archive, fileIndex, 0);
    if (fileInArchive == NULL) {
        std::cerr << "Error opening file '" << fileNameInZip << "' inside archive." << std::endl;
        zip_close(archive);
        return 1;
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
    }
    // Close the ZIP archive
    zip_close(archive);

    std::cout << "readed " << pos - buffer << " bytes" << std::endl;

    json_object *root = json_object_from_file("contact.json");

    json_object_put(root);
    std::cout << "json parsed " << std::endl;


    
    delete[] buffer;
    return 0;
}
