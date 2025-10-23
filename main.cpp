#include "HttpRequest.h"
#include "HttpResponse.h"
#include "Socket.h"
#include <ctime>
#include <iomanip>
#include <sys/types.h>
#include <sys/stat.h>

/*
* Adds unchanging HTTP headers
* @param msg The HttpMessage object whose headers will updated
*/
void std_headers(HttpMessage&);
/*
* @return The current date and time in the desired format
*/
std::string getGMTDateTime();
/*
* Sends the contents of an HttpMessage object on a given socket
* @param c socket
* @param msg HttpMessage
* @return The number of bytes sent
*/
ssize_t send_on(Socket&,HttpMessage&);
/*
* Trims white space of the beginning and end of a given string
* @param str string to trim
* @return trimmed string
*/
std::string trim(const std::string &str);

const std::string DEFAULT_HOSTNAME = "0.0.0.0";
const int DEFAULT_PORT = 65000;


int main(int argc, char *argv[])
{   
    Socket s(DEFAULT_HOSTNAME, DEFAULT_PORT);
    s.listen();
    int buffer_size = 200000;
    char buf[buffer_size];

    std::string doc_root = "/home/jshank/public_html";
    std::string default_index = "index.html";  // index.htm, home.htm, default.htm
    std::unordered_map<std::string, std::string> file_types =
    {
        {"html","text/html"},
        {"css","text/css"},
        {"png","image/png"},
        {"jpg","image/jpeg"},
        {"jpeg","image/jpeg"},
        {"ico","image/x-icon"}
    };

    while(true)
    {
        Socket c(s.accept());

        int received = c.recv(buf, buffer_size);

        //build all the object we need
        HttpRequest req = HttpRequest();
        HttpResponse resp = HttpResponse();
        //adds typical headers like Server and Connection
        std_headers(resp);
        resp.set_version("1.1");
        req.unmarshal(buf);

        //make sure the request is a "GET"
        if (req.get_method().compare("GET") != 0)
        {
           resp.set_code(405);
           resp.set_message("Method Not Allowed");
           send_on(c,resp);
        }
        // Weed out conditional GET methods
        else if(req.has_header("If-modified-since"))
        {
            resp.set_code(304);
            resp.set_message("Not Modified");
        }
        else
        {
            //Now we know that we are dealing with a non-conditional GET method

            //Start the process of finding the requested file
            std::string path = req.get_path();
            trim(path);
            if(path.empty())
            {
                resp.set_code(400);
                resp.set_message("Bad Request");
            }
            else
            {
                // Basically looking for GETs that request the document root, "/"
                if(path.back() == '/')
                {
                    path = path + "index.html";
                }

                // Configures a document root
                std::string file_name = doc_root + path;

                struct stat file_data;
                if(stat(file_name.c_str(), &file_data) != 0)
                {
                    //file doesn't exist (likely) or invalid path like "filename/"
                    std::cerr << "error stat()'ing file: " << file_name << std::endl;

                    resp.set_code(404);
                    resp.set_message("Not Found");
                }


                // determine the size and mod date of the file with stat()
                long file_size = static_cast<long>(file_data.st_size);

                std::string mod_time = std::string(ctime(&file_data.st_mtime));
                mod_time.pop_back(); //mod_time has a '\n' at the back by default

                // Find file extension
                std::string extension = file_name.substr(file_name.find_last_of('.') + 1);


                // Make sure that everything has been good up to this point
                if(resp.get_code() != 404)
                {
                    // if so, add headers
                    try
                    {
                        resp.add_header("Content-type",file_types.at(extension));
                        resp.add_header("Content-length",std::to_string(file_size));
                        resp.add_header("Last-modified",mod_time);
                    }
                    catch(const std::exception& e)
                    {
                        // idek how this would happen
                        resp.set_code(500);
                        resp.set_message("Internal Server Error");
                    }
                }

                if( (resp.get_code() != 500) && (resp.get_code() != 404) )
                {
                    resp.set_code(200);
                    resp.set_message("OK");

                    //now actually add the content
                    
                    // Pass file meta data to set_body, it handles the file streams for memory allocation purposes
                    resp.set_body(file_name,file_size);
                }
            }
        }
        
        std::ofstream output("log.txt", std::ios::app); //append mode
        std::string log_message = "---------------------------\n";
        log_message += "Remote IP Address: " + c.get_remote() + '\n';
        log_message += "Date: " + getGMTDateTime() + "\n";
        log_message += "Method: " + req.get_method() + "\n";
        log_message += "Path: " + req.get_path() + "\n";
        log_message += "Code: " + std::to_string(resp.get_code()) + "\n";
        log_message += "Sent " + std::to_string(send_on(c,resp)) + " bytes\n";
        std::cout << log_message;
        output << log_message << "\nSent:\n\n" << resp.to_string().substr(0,1028) << "\n\n";

        output.close();
        c.close(); // non-persistant http
    }
    s.close();


    return 0;
}


void std_headers(HttpMessage &msg)
{
    std::string date_string;

    std::unordered_map<std::string, std::string> headers = 
    {
        {"Server", "cs435/1.0"},
        {"Date", getGMTDateTime()},
        {"Connection", "close"}
    };

    msg.add_header(headers);
}

std::string getGMTDateTime()
{
    std::time_t now = std::time(nullptr);
    std::tm *gmt = std::gmtime(&now); // Get GMT time

    std::ostringstream oss;
    oss << std::put_time(gmt, "%a, %d %b %Y %H:%M:%S GMT");

    return oss.str();
}

ssize_t send_on(Socket &c, HttpMessage & msg)
{
    int message_len;
    unsigned const char * message = msg.marshal(message_len);
    return c.send(message,message_len);
}

std::string trim(const std::string &str)
{
    size_t first = str.find_first_not_of(" \t\n\r\f\v"); // Find first non-whitespace character
    if (first == std::string::npos) return ""; // If no non-whitespace found, return empty string
    
    size_t last = str.find_last_not_of(" \t\n\r\f\v"); // Find last non-whitespace character
    return str.substr(first, last - first + 1); // Extract trimmed substring
}