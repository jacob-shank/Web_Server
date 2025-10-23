#include "HttpResponse.h"

std::string HttpResponse::to_string()
{
    int n;
    marshal(n);
    return marshaled_data_;
}
void HttpResponse::set_code(int code)
{
    code_ = code;
}
void HttpResponse::set_message(std::string message)
{
    message_ = message;
}
int HttpResponse::get_code()
{       
    return code_;
}
void HttpResponse::unmarshal(char * buf)
{
    std::stringstream sstream;
    sstream << buf;

    //now parse
    sstream >> http_version_ >> code_;
    std::getline(sstream, message_);
    
    //some need a little more attention
    http_version_ = http_version_.substr(5); //HTTP/1.1   the first 1 is in position 5
    
    //now a loop to get the headers
    std::string next_header, key, value;
    while (std::getline(sstream, next_header))   // Read the next full line 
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
    while(std::getline(sstream,next_line))
    {
        body_stream << (next_line + "\r\n");
    }
    body_size_ = body_stream.str().size() + 1; //+1 for the null terminator
    
    //Reset body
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
unsigned const char * HttpResponse::marshal(int & message_size)
{
    std::stringstream response; 
    response << "HTTP/" << http_version_ << " " << code_ << " " << message_ << "\r\n";
    for (const auto& pair : headers_)
    {
        response << pair.first << ": " << pair.second << "\r\n";
    }
    response << "\r\n";

    response.write(body_, body_size_);
    (body_ != nullptr) && (body_[0] != '\0') ? response << "\r\n": response << "";
    
    marshaled_data_ = response.str();
    message_size = marshaled_data_.length();

    return reinterpret_cast<unsigned const char *>(marshaled_data_.c_str());
}