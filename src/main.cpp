#include <iostream>
#include <json-c/json.h>
#include "read-zip.hpp"

using namespace std;

void work(json_object *root) {
    json_object *state = json_object_object_get(root, "state");

    if (!state) {
        std::cout << "state object not found in json" << std::endl;
        return;
    }

    enum json_type type;
    json_object_object_foreach(state, key, val) {
        type = json_object_get_type(val);
        if (type == json_type_object) {
            const char* engee_type  = json_object_get_string(json_object_object_get(val, "type"));
            std::cout << "object " << key << " is " << engee_type << std::endl;
        }
    }
}


int main(int argc, char *argv[]){
    if (argc <= 1) {
        std::cout << "provide file name" << std::endl;
        return 1;
    }

    const char* zipFileName = argv[1]; // Replace with your ZIP file name
    
    char* buffer = readOneFileFromZip(zipFileName, "root.json");
    
    if (!buffer) {
        std::cout << "Unzip error" << std::endl;
        return 1;
    }

    json_object *root = json_tokener_parse(buffer);
    delete[] buffer;

    work(root);

    json_object_put(root);
    return 0;
}

