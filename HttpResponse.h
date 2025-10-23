#include "HttpMessage.h"

class HttpResponse : public HttpMessage
{
    public:
        HttpResponse() : HttpMessage() {}
        ~HttpResponse() {}

        std::string to_string();
        unsigned const char * marshal(int&);
        void unmarshal(char *);
        void set_code(int);
        void set_message(std::string);
        int get_code();
    private:
        int code_;
        std::string message_;
};