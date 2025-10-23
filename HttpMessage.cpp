#include "HttpMessage.h"

HttpMessage::HttpMessage()
{
    body_ = nullptr;
    body_size_ = 0;
}
HttpMessage::~HttpMessage()
{
    if(body_ != nullptr)
    {
        delete [] body_;
    }
}
void HttpMessage::set_path(std::string path)
{
    path_ = path;
}
void HttpMessage::set_body(std::string file_name, long file_size)
{ 
    if(body_ != nullptr)
    {
        delete [] body_;
        body_ = nullptr;
        body_size_ = 0;
    }
    body_size_ = file_size;
    std::ifstream f = std::ifstream(file_name, std::ios::in | std::ios::binary);
    body_ = new char[body_size_];
    f.read(body_, body_size_);
    f.close();
}
void HttpMessage::set_version(std::string version)
{
    http_version_ = version;
}
std::string HttpMessage::get_body()
{
    return body_;
}
std::string HttpMessage::get_path()
{
    return path_;
}
void HttpMessage::add_header(std::string header, std::string value)
{
    headers_.insert({header, value});
}
void HttpMessage::add_header(std::unordered_map<std::string, std::string> headers)
{
    headers_.merge(headers);
}
std::string HttpMessage::get_header(std::string header)
{
    std::string value;
    try
    {
        value = headers_.at(header);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    return value;
}
bool HttpMessage::has_header(std::string key)
{
    return headers_.find(key) != headers_.end();
}
