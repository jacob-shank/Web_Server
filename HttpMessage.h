#pragma once

#include <unordered_map>
#include <sstream>
#include <string>
#include <cerrno>
#include <iostream>
#include <fstream>
#include <cstring>

class HttpMessage
{
    public:
        HttpMessage();
        virtual ~HttpMessage();

        void set_path(std::string path); // set the path to the target resource
        /*
        * Takes file meta data and overwrites the body with the file's data
        */
        void set_body(std::string file_name, long file_size);
        void set_version(std::string);
        std::string get_body();
        std::string get_path();
        void add_header(std::string header, std::string value); // add a header to the request
        void add_header(std::unordered_map<std::string, std::string> headers);
        bool has_header(std::string key);
        //std::string to_string();  // prints the request formatted like the requests we saw in class
        std::string get_header(std::string header); // return the value of the specified header

        virtual unsigned const char * marshal(int&)=0;
        virtual void unmarshal(char *)=0;

    protected:
        char * body_;
        ssize_t body_size_;
        std::string path_;
        std::string http_version_;
        std::unordered_map<std::string, std::string> headers_;
        std::string marshaled_data_;
};