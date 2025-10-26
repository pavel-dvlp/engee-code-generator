#include <iostream>
#include "../includes/zip_file.hpp"
// #include <dlfcn.h>

using namespace std;

int main(int argc, char *argv[]){
    std::cout << argc << std::endl;

if(argc <= 1)
    {
        std::cout << "usage: " << argv[0] << " filename" << std::endl;
        return 0;
    }
    
    miniz_cpp::zip_file file(argv[1]);
    file.printdir();
    
    // void* handle = dlopen("libzip.so", RTLD_LAZY);
    // if (!handle) {
    //     std::cerr << "Cannot open library: " << dlerror() << std::endl;
    //     return 1;
    // }

    // // Reset errors
    // dlerror();

    // // Get a pointer to the function
    // typedef void (*greet_func_t)();
    // greet_func_t greet_func = (greet_func_t)dlsym(handle, "greet");

    // const char* dlsym_error = dlerror();
    // if (dlsym_error) {
    //     std::cerr << "Cannot load symbol 'greet': " << dlsym_error << std::endl;
    //     dlclose(handle);
    //     return 1;
    // }

    // // Call the function
    // greet_func();

    // // Close the library
    // dlclose(handle);


    // const char* zipFileName = "archive.zip"; // Replace with your ZIP file name
    // int err;

    // // Open the ZIP archive
    // zip* archive = zip_open(zipFileName, 0, &err);

    // if (archive == NULL) {
    //     char errstr[1024];
    //     zip_error_to_str(errstr, sizeof(errstr), err, errno);
    //     std::cerr << "Error opening ZIP archive: " << errstr << std::endl;
    //     return 1;
    // }

    // std::cout << "Successfully opened ZIP archive: " << zipFileName << std::endl;
    // std::cout << "Files in archive:" << std::endl;

    // // Get the number of files in the archive
    // zip_int64_t num_files = zip_get_num_entries(archive, 0);

    // // Iterate through each file and print its name
    // for (zip_int64_t i = 0; i < num_files; ++i) {
    //     const char* name = zip_get_name(archive, i, 0);
    //     if (name != NULL) {
    //         std::cout << "- " << name << std::endl;
    //     }
    // }

    // // Close the ZIP archive
    // zip_close(archive);





    return 0;
}
