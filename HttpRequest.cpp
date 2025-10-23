#include "HttpRequest.h"

std::string HttpRequest::to_string()
{
    int n;
    marshal(n);
    return marshaled_data_;
}
void HttpRequest::set_method(std::string method)
{
    method_ = method;
}
std::string HttpRequest::get_method()
{
    return method_;
}
unsigned const char * HttpRequest::marshal(int & message_size)
{
    std::stringstream packed_stream;
    packed_stream << method_ << " " << path_ << " HTTP/" << http_version_ << "\r\n";
    for (const auto& pair : headers_)
    {
        packed_stream << pair.first << ": " << pair.second << "\r\n";
    }
    packed_stream << "\r\n";

    packed_stream.write(body_, body_size_);
    (body_ != nullptr) && (body_[0] != '\0') ? packed_stream << "\r\n": packed_stream << "";

    message_size = static_cast<int>(packed_stream.str().length());
    marshaled_data_ = packed_stream.str();

    return reinterpret_cast<unsigned const char *>(marshaled_data_.c_str());
}
void HttpRequest::unmarshal(char * buf)
{
    std::stringstream stream;
    stream << buf;
    stream >> method_ >> path_;
    
    //for the version, get the rest of the line then trim it
    std::getline(stream, http_version_);
    http_version_ = http_version_.substr(5);

    //now a loop to get the headers
    std::string next_header, key, value;
    while (std::getline(stream, next_header))   // Read the next full line 
    {        
        // Split the header into key and value
        size_t colon_pos = next_header.find(':');
        if (colon_pos != std::string::npos)
        {
            key = next_header.substr(0, colon_pos);  // Header key
            value = next_header.substr(colon_pos + 1);  // Header value
            // Trim spaces from the value
            value.erase(0, value.find_first_not_of(" \t"));
            headers_.insert({key, value});
        }
        else //found a line with no :, we are now in the body
        {
            break;
        }
    }

    //now at the body of the response
    std::string next_line = "";
    std::stringstream body_stream;
    while(std::getline(stream,next_line))
    {
        body_stream << (next_line + "\r\n");
    }
    body_size_ = body_stream.str().size() + 1; //+1 for the null terminator

    //reset the body_ buffer
    if(body_ != nullptr)
    {
        delete [] body_;
        body_ = nullptr;
        body_size_ = 0;
    }
    body_ = new char[body_size_];

    //now build it
    std::memcpy(body_, body_stream.str().c_str(), body_size_);
    body_[body_size_] = '\0';
}