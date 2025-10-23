#include "HttpMessage.h"

class HttpRequest : public HttpMessage
{
    public:
        HttpRequest() : HttpMessage() {}
        ~HttpRequest() {}

        void set_method(std::string method); // set the method to "GET" or "POST"
        std::string get_method();
        std::string to_string();
        unsigned const char * marshal(int&);
        void unmarshal(char *);
    private:
        std::string method_;
};