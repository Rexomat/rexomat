/**
 * Example for the ESP32 HTTP(S) Webserver
 *
 * IMPORTANT NOTE:
 * To run this script, you need to
 *  1) Enter your WiFi SSID and PSK below this comment
 *
 * This script will install an HTTPS Server on your ESP32 with the following
 * functionalities:
 *  - Show simple page on web server root
 *  - 404 for everything else
 *
 * In contrast to the other examples, the certificate and the private key will be
 * generated on the ESP32, so you do not need to provide them here.
 * (this means no need to run create_cert.sh)
 */

#include "rex.h"
#if USE_HTTPS == 1
#include <WiFi.h>
#include <HTTPSServer.hpp>
#include <SSLCert.hpp>
#include <HTTPRequest.hpp>
#include <HTTPResponse.hpp>
#include <HTTPBodyParser.hpp>
#include <HTTPMultipartBodyParser.hpp>
#include <HTTPURLEncodedBodyParser.hpp>

char contentTypes[][2][32] = {
    {".txt", "text/plain"},
    {".html", "text/html"},
    {".png", "image/png"},
    {".jpg", "image/jpg"},
    {"", ""}};

using namespace httpsserver;

// unsigned char my_p_key[P_KEY_LEN];
int p_key_len = 0, pr_key_len = 0;
unsigned char *my_pr_key = NULL;
unsigned char *my_p_key = NULL;
// unsigned char my_pr_key[2048];

SSLCert *cert;
HTTPSServer *https_server;
HTTPServer *http_server;
HTTPResponse *my_http;
HTTPRequest *my_req;

// See the static-page example for how handler functions work.
// The comments in setup() describe what each handler function does in this example.
void handleNewRoot(HTTPRequest *req, HTTPResponse *res);
void handleFormUpload(HTTPRequest *req, HTTPResponse *res);
void handleFormEdit(HTTPRequest *req, HTTPResponse *res);
void handleFile(HTTPRequest *req, HTTPResponse *res);
void handleDirectory(HTTPRequest *req, HTTPResponse *res);
void handle404(HTTPRequest *req, HTTPResponse *res);

void handleRoot(HTTPRequest *req, HTTPResponse *res);

std::string htmlEncode(std::string data)
{
  // Quick and dirty: doesn't handle control chars and such. Don't use it in production code
  const char *p = data.c_str();
  std::string rv = "";
  while (p && *p)
  {
    char escapeChar = *p++;
    switch (escapeChar)
    {
    case '&':
      rv += "&amp;";
      break;
    case '<':
      rv += "&lt;";
      break;
    case '>':
      rv += "&gt;";
      break;
    case '"':
      rv += "&quot;";
      break;
    case '\'':
      rv += "&#x27;";
      break;
    case '/':
      rv += "&#x2F;";
      break;
    default:
      rv += escapeChar;
      break;
    }
  }
  return rv;
}

#define NEWPKIKEY 1 //
void handleButtonform(HTTPRequest *req, HTTPResponse *res);

void https_setup()
{

  // if(NEWPKIKEY == 1) removepub();
  if (bitRead64(ext_station_config, CONFIG_USE_HTTPS))
  {
    RexPrintfln((char *) "Creating/reading certificate...");

    if (loadpub() == true)
    {
      cert = new SSLCert(my_p_key, p_key_len, my_pr_key, pr_key_len);
      RexPrintf((char *) "Cert loaded succesful ");
    }
    else
    {
      cert = new SSLCert();
      RexPrintf((char *) "\nLoad of Cert failed , create new");
      int createCertResult = createSelfSignedCert(
          *cert,
          KEYSIZE_2048,
          "CN=fritz.box,O=Rex@work,C=DE",
          "20240101000000",
          "20350101000000");
      if (createCertResult != 0)
      {
        RexPrintf((char *) "Error generating certificate");
        return;
      }
      RexPrintfln((char *) "NEW Certificate created with success");
    }
    https_server = new HTTPSServer(cert);

    p_key_len = cert->getCertLength();
    if (p_key_len > P_KEY_LEN)
    {
      RexPrintf((char *) "Public Key Lenght Error");
      return;
    }
    my_p_key = (unsigned char *)malloc(p_key_len + 1);
    memcpy(my_p_key, (void *)cert->getCertData(), p_key_len);
    for (int u = 0; u < p_key_len; u++)
    {
      RexPrintf((char *) "%x", my_p_key[u]);
    }
    RexPrintf((char *) "\n");
    pr_key_len = cert->getPKLength();
    my_pr_key = (unsigned char *)malloc(pr_key_len);
    memcpy(my_pr_key, (void *)cert->getPKData(), pr_key_len);
    for (int u = 0; u < pr_key_len; u++)
    {
      RexPrintf((char *) "%x", my_pr_key[u]);
    }
    RexPrintf((char *) "\n");
    savepub();
    // savepub(,pr_key_len);
    RexPrintf((char *) " \n Cert Len = %d  Public key Len %d\n", p_key_len, pr_key_len);
    free(my_p_key);
    free(my_pr_key);
  }
  else
  {
    RexPrintfln((char *) "USE HTTP Server");

    http_server = new HTTPServer(80); // NO HTTPS
    https_server = (HTTPSServer *)http_server;
  }
  RexPrintfln(WiFi.localIP());

  ResourceNode *nodeRoot = new ResourceNode("/", "GET", &handleRoot);
  ResourceNode *nodePostRoot = new ResourceNode("/", "POST", &handleRoot);
  // The root node shows a static page with a link to the file directory and a small
  // HTML form that allows uploading new forms
  ResourceNode *nodeNewRoot = new ResourceNode("/newroot", "GET", &handleNewRoot);
  // The handleFormUpload handler handles the file upload from the root node. As the form
  // is submitted via post, we need to specify that as handler method here:
  ResourceNode *nodeFormUpload = new ResourceNode("/upload", "POST", &handleFormUpload);

  // For the editor, we use the same handler function and register it with the GET and POST
  // method. The handler decides what to do based on the method used to call it:
  ResourceNode *nodeFormEdit = new ResourceNode("/edit", "GET", &handleFormEdit);
  ResourceNode *nodeFormEditDone = new ResourceNode("/edit", "POST", &handleFormEdit);

  // To keep track of all uploaded files, we provide a directory listing here with an edit
  // button for text-based files:
  ResourceNode *nodeDirectory = new ResourceNode("/public", "GET", &handleDirectory);

  // And of course we need some way to retrieve the file again. We use the placeholder
  // feature in the path to do so:
  ResourceNode *nodeFile = new ResourceNode("/public/*", "GET", &handleFile);

  ResourceNode *nodeBRoot = new ResourceNode("/buttonform", "GET", &handleButtonform);
  ResourceNode *nodePRoot = new ResourceNode("/buttonform", "POST", &handleButtonform);
  // 404 node has no URL as it is used for all requests that don't match anything else
  ResourceNode *node404 = new ResourceNode("", "GET", &handle404);

  https_server->registerNode(nodeRoot);
  https_server->registerNode(nodeBRoot);
  https_server->registerNode(nodePRoot);
  https_server->registerNode(nodeNewRoot);
  https_server->registerNode(nodePostRoot);
  https_server->registerNode(nodeFormUpload);
  https_server->registerNode(nodeFormEdit);
  https_server->registerNode(nodeFormEditDone);
  https_server->registerNode(nodeDirectory);
  https_server->registerNode(nodeFile);
  https_server->setDefaultNode(nodeRoot);
  https_server->start();

  if (https_server->isRunning())
  {
    RexPrintfln((char *) "Server ready.");
  }
}

void handleButtonform(HTTPRequest *req, HTTPResponse *res)
{
  // First, we need to check the encoding of the form that we have received.
  // The browser will set the Content-Type request header, so we can use it for that purpose.
  // Then we select the body parser based on the encoding.
  // Actually we do this only for documentary purposes, we know the form is going
  // to be multipart/form-data.
  HTTPBodyParser *parser;
  std::string contentType = req->getHeader("Content-Type");

  // The content type may have additional properties after a semicolon, for exampel:
  // Content-Type: text/html;charset=utf-8
  // Content-Type: multipart/form-data;boundary=------s0m3w31rdch4r4c73rs
  // As we're interested only in the actual mime _type_, we strip everything after the
  // first semicolon, if one exists:
  RexPrintf((char *) "HTTP REQ :");
  RexPrintfln(req->getRequestString().c_str());
  RexPrintf((char *) "HTTP RES :");
  if (req->getMethod() == "GET")
    RexPrintf((char *) "\nGET Buttonform");
  else
    RexPrintf((char *) "\nPOST Buttonform");

  parser = new HTTPMultipartBodyParser(req);

  res->println("<html><head><title>File Upload</title></head><body><h1>File Upload</h1>");

  // We iterate over the fields. Any field with a filename is uploaded.
  // Note that the BodyParser consumes the request body, meaning that you can iterate over the request's
  // fields only a single time. The reason for this is that it allows you to handle large requests
  // which would not fit into memory.
  bool didwrite = false;

  // parser->nextField() will move the parser to the next field in the request body (field meaning a
  // form field, if you take the HTML perspective). After the last field has been processed, nextField()
  // returns false and the while loop ends.
  while (parser->nextField())
  {
    // For Multipart data, each field has three properties:
    // The name ("name" value of the <input> tag)
    // The filename (If it was a <input type="file">, this is the filename on the machine of the
    //   user uploading it)
    // The mime type (It is determined by the client. So do not trust this value and blindly start
    //   parsing files only if the type matches)
    std::string name = parser->getFieldName();
    std::string filename = parser->getFieldFilename();
    std::string mimeType = parser->getFieldMimeType();
    // We log all three values, so that you can observe the upload on the serial monitor:
    RexPrintf((char *) "handleFormUpload: field name='%s', filename='%s', mimetype='%s'\n", name.c_str(), filename.c_str(), mimeType.c_str());

    // Double check that it is what we expect
    if (name != "file")
    {
      RexPrintfln((char *) "Skipping unexpected field");
      break;
    }

    // You should check file name validity and all that, but we skip that to make the core
  }
  if (!didwrite)
  {
    res->println("<p>Did not write any file</p>");
  }
  res->println("</body></html>");
  delete parser;
}

void handleRoot(HTTPRequest *req, HTTPResponse *res)
{
  // Status code is 200 OK by default.
  // We want to deliver a simple HTML page, so we send a corresponding content type:
  my_http = res;
  my_req = req;
  std::__cxx11::string test1;
  res->setHeader("Content-Type", "text/html");

  // Just the regular HTML document structure, nothing special to forms here....
  res->println("<!DOCTYPE html>");
  res->println("<html>");
  res->print("<head><title>");
  res->print(machine);
  res->println(":");
  if (myIP[3] != 0)
    res->println(myIP.toString());
  else
    res->println(myWiFiIP.toString());
  res->println(" </title></head>");
  res->println("<body>");
  res->println("<h2> REQ String:");
  res->println(req->getRequestString().c_str());
  RexPrintfln(req->getRequestString().c_str());
  httpsserver::ResourceParameters *webparam = req->getParams();

  // RexPrintf((char *) " Param : ");   for(int zu=0; zu < webparam->getQueryParameterCount();zu++) { RexPrintf((char *) "%s",webparam->getQueryParameter(zu).c_str());}
  // RexPrintf((char *) " Param : ");   RexPrintfln(webparam->);
  one_rex_web();
}

void https_loop()
{

  https_server->loop();

  // delay(10);
}

/*
// Variablen für justierbare Schwellwerte
float vbat_min=M_VBATT_MIN_ALERT;
float vbat_max=M_VBATT_MAX_ALERT;
float abat_min=M_ABATT_MIN_ALERT;
float abat_max=M_ABATT_MAX_ALERT;
float vpan_min=M_VPANEL_MIN_ALERT;
float vpan_max=M_VPANEL_MAX_ALERT;
float apan_min=M_APANEL_MIN_ALERT;
float apan_max=M_APANEL_MAX_ALERT;
float vuse_min=M_VUSE_MIN_ALERT;
float vuse_max=M_VUSE_MAX_ALERT;
float ause_min=M_AUSE_MIN_ALERT;
float ause_max=M_AUSE_MAX_ALERT;

*/
String escapedMac = "";

#if USE_ALEXA == 1
void serveDescription() // Alexa
{
  IPAddress localIP = WiFi.localIP();
  char s[16];
  sprintf(s, "%d.%d.%d.%d", localIP[0], localIP[1], localIP[2], localIP[3]);
  char buf[1024];

  sprintf_P(buf, PSTR("<?xml version=\"1.0\" ?>"
                      "<root xmlns=\"urn:schemas-upnp-org:device-1-0\">"
                      "<specVersion><major>1</major><minor>0</minor></specVersion>"
                      "<URLBase>http://%s:80/</URLBase>"
                      "<device>"
                      "<deviceType>urn:schemas-upnp-org:device:Basic:1</deviceType>"
                      "<friendlyName>Espalexa (%s:80)</friendlyName>"
                      "<manufacturer>Royal Philips Electronics</manufacturer>"
                      "<manufacturerURL>http://www.philips.com</manufacturerURL>"
                      "<modelDescription>Philips hue Personal Wireless Lighting</modelDescription>"
                      "<modelName>Philips hue bridge 2012</modelName>"
                      "<modelNumber>929000226503</modelNumber>"
                      "<modelURL>http://www.meethue.com</modelURL>"
                      "<serialNumber>%s</serialNumber>"
                      "<UDN>uuid:2f402f80-da50-11e1-9b23-%s</UDN>"
                      "<presentationURL>index.html</presentationURL>"
                      "</device>"
                      "</root>"),
            s, s, escapedMac.c_str(), escapedMac.c_str());

  https_server->print(200, "text/xml", buf);
}
#endif

#if USE_NO_LittleFS == 0
// File Upload
File fsUploadFile; // a File object to temporarily store the received file
/*
String getContentType(String filename); // convert the file extension to the MIME type
bool handleFileRead(String path);       // send the right file to the client (if it exists)
void handleFileUpload();                // upload a new file to the LittleFS
*/
String getContentType(String filename)
{ // convert the file extension to the MIME type
  if (filename.endsWith(".html"))
    return "text/html";
  else if (filename.endsWith(".css"))
    return "text/css";
  else if (filename.endsWith(".js"))
    return "application/javascript";
  else if (filename.endsWith(".ico"))
    return "image/x-icon";
  else if (filename.endsWith(".gz"))
    return "application/x-gzip";
  return "text/plain";
}

bool handleFileRead(String path)
{
  /*   RexPrintfln((char *) "handleFileRead: " + path);
   if (path.endsWith("/"))
     path += "index.html";                    // If a folder is requested, send the index file
   String contentType = getContentType(path); // Get the MIME type
   String pathWithGz = path + ".gz";
   if (LittleFS.exists(pathWithGz) || LittleFS.exists(path))
   {                                                           // If the file exists, either as a compressed archive, or normal
     if (LittleFS.exists(pathWithGz))                            // If there's a compressed version available
       path += ".gz";                                          // Use the compressed verion
     File file = LittleFS.open(path, "r");                       // Open the file
     size_t sent = http_server->streamFile(file, contentType); // Send it to the client
     file.close();                                             // Close the file again
     RexPrintfln(String("\tSent file: ") + path);
     return true;
   }
   RexPrintfln(String("\tFile Not Found: ") + path); // If the file doesn't exist, return false
   return false;*/
  return false;
}

void handleFileUpload()
{ // upload a new file to the LittleFS
}
#else
void handleFileUpload()
{
}
bool handleFileRead(String path)
{
}
#endif

#if HAS_SD == 1 && not defined ARDUINO_ARCH_SAM
#warning Projekt USE SD

#include <SD.h>

/*
 *
 button { background-color: blue; width: 200px; font-size: 20px; padding: 10px; border-radius: 5px; border: 3px solid yellow; color: white; cursor: pointer; }

<button id="ID">I'm a Button</button>
 */

void handleFileUpload2SD()
{ // upload a new file to the LittleFS
}

#endif // SD

void testme(char *text123)
{
  RexPrintfln(text123);
}

void webserver_start()
{
  https_setup();
}

void rex_web()
{
}

void handleHome()
{
  // HTTPSERVERResponse(200, "text/plain", "Home");
}
void handleSettings()
{
  // HTTPSERVERResponse
  // my_http-> (200, "text/plain", "Settings");
}

void handleNotFound()
{
}

// http://192.168.2.197/?pin=020SERVOPLUS

#include <HTTPBodyParser.hpp>
#include <HTTPMultipartBodyParser.hpp>
#include <HTTPURLEncodedBodyParser.hpp>

void handleNewRoot(HTTPRequest *req, HTTPResponse *res)
{
  // Status code is 200 OK by default.
  // We want to deliver a simple HTML page, so we send a corresponding content type:
  res->setHeader("Content-Type", "text/html");

  // Just the regular HTML document structure, nothing special to forms here....
  res->println("<!DOCTYPE html>");
  res->println("<html>");
  res->println("<head><title>Very simple file server</title></head>");
  res->println("<body>");
  res->println("<h1>Very simple file server</h1>");
  res->println("<p>This is a very simple file server to demonstrate the use of POST forms. </p>");

  // The link to the file listing (/public is produced by handleDirectory())
  res->println("<h2>List existing files</h2>");
  res->println("<p>See <a href=\"/public\">/public</a> to list existing files and retrieve or edit them.</p>");

  // Here comes the upload form. Note the enctype="multipart/form-data". Only by setting that enctype, you
  // will be able to upload a file. If you miss it, the file field will only contain the filename.
  // Method is POST, which matches the way that nodeFormUpload is configured in setup().
  res->println("<h2>Upload new file</h2>");
  res->println("<p>This form allows you to upload files (text, jpg and png supported best). It demonstrates multipart/form-data.</p>");
  res->println("<form method=\"POST\" action=\"/upload\" enctype=\"multipart/form-data\">");
  res->println("file: <input type=\"file\" name=\"file\"><br>");
  res->println("<input type=\"submit\" value=\"Upload\">");
  res->println("</form>");

  res->println("</body>");
  res->println("</html>");
}

void handleFormUpload(HTTPRequest *req, HTTPResponse *res)
{
  // First, we need to check the encoding of the form that we have received.
  // The browser will set the Content-Type request header, so we can use it for that purpose.
  // Then we select the body parser based on the encoding.
  // Actually we do this only for documentary purposes, we know the form is going
  // to be multipart/form-data.
  HTTPBodyParser *parser;
  std::string contentType = req->getHeader("Content-Type");

  // The content type may have additional properties after a semicolon, for exampel:
  // Content-Type: text/html;charset=utf-8
  // Content-Type: multipart/form-data;boundary=------s0m3w31rdch4r4c73rs
  // As we're interested only in the actual mime _type_, we strip everything after the
  // first semicolon, if one exists:
  size_t semicolonPos = contentType.find(";");
  if (semicolonPos != std::string::npos)
  {
    contentType = contentType.substr(0, semicolonPos);
  }

  // Now, we can decide based on the content type:
  if (contentType == "multipart/form-data")
  {
    parser = new HTTPMultipartBodyParser(req);
  }
  else
  {
    RexPrintf((char *) "Unknown POST Content-Type: %s\n", contentType.c_str());
    return;
  }

  res->println("<html><head><title>File Upload</title></head><body><h1>File Upload</h1>");

  // We iterate over the fields. Any field with a filename is uploaded.
  // Note that the BodyParser consumes the request body, meaning that you can iterate over the request's
  // fields only a single time. The reason for this is that it allows you to handle large requests
  // which would not fit into memory.
  bool didwrite = false;

  // parser->nextField() will move the parser to the next field in the request body (field meaning a
  // form field, if you take the HTML perspective). After the last field has been processed, nextField()
  // returns false and the while loop ends.
  while (parser->nextField())
  {
    // For Multipart data, each field has three properties:
    // The name ("name" value of the <input> tag)
    // The filename (If it was a <input type="file">, this is the filename on the machine of the
    //   user uploading it)
    // The mime type (It is determined by the client. So do not trust this value and blindly start
    //   parsing files only if the type matches)
    std::string name = parser->getFieldName();
    std::string filename = parser->getFieldFilename();
    std::string mimeType = parser->getFieldMimeType();
    // We log all three values, so that you can observe the upload on the serial monitor:
    RexPrintf((char *) "handleFormUpload: field name='%s', filename='%s', mimetype='%s'\n", name.c_str(), filename.c_str(), mimeType.c_str());

    // Double check that it is what we expect
    if (name != "file")
    {
      RexPrintfln((char *) "Skipping unexpected field");
      break;
    }

    // You should check file name validity and all that, but we skip that to make the core
    // concepts of the body parser functionality easier to understand.
    std::string pathname = "/public/" + filename;

    // Create a new file on LittleFS to stream the data into
    File file = LittleFS.open(pathname.c_str(), "w");
    size_t fileLength = 0;
    didwrite = true;

    // With endOfField you can check whether the end of field has been reached or if there's
    // still data pending. With multipart bodies, you cannot know the field size in advance.
    while (!parser->endOfField())
    {
      byte buf[512];
      size_t readLength = parser->read(buf, 512);
      file.write(buf, readLength);
      fileLength += readLength;
    }
    file.close();
    res->printf("<p>Saved %d bytes to %s</p>", (int)fileLength, pathname.c_str());
  }
  if (!didwrite)
  {
    res->println("<p>Did not write any file</p>");
  }
  res->println("</body></html>");
  delete parser;
}

void handleFormEdit(HTTPRequest *req, HTTPResponse *res)
{
  // This handler function does two things:
  // For GET: Show an editor
  // For POST: Handle editor submit
  if (req->getMethod() == "GET")
  {
    // Initial request. Get filename from request parameters and return form.
    // The filename is in the URL, so we need to use the query params here:
    // (URL is like /edit?filename=something.txt)
    auto params = req->getParams();
    std::string filename;
    bool hasFilename = params->getQueryParameter("filename", filename);
    std::string pathname = std::string("/public/") + filename;

    // Start writing the HTML output
    res->println("<html><head><title>Edit File</title><head><body>");

    // Try to open the file from LittleFS
    File file = LittleFS.open(pathname.c_str());
    if (!hasFilename)
    {
      // No ?filename=something parameter was given
      res->println("<p>No filename specified.</p>");
    }
    else if (!file.available())
    {
      // The file didn't exist in the LittleFS
      res->printf("<p>File not found: %s</p>\n", pathname.c_str());
    }
    else
    {
      // We have a file, render the form:
      res->printf("<h2>Edit content of %s</h2>\n", pathname.c_str());

      // Start writing the form. The file content will be shown in a <textarea>, so there is
      // no file upload happening (from the HTML perspective). For that reason, we use the
      // x-www-form-urlencoded enctype as it is much more efficient:
      res->println("<form method=\"POST\" enctype=\"application/x-www-form-urlencoded\">");

      // Store the filename hidden in the form so that we know which file to update when the form
      // is submitted
      res->printf("<input name=\"filename\" type=\"hidden\" value=\"%s\">", filename.c_str());
      res->print("<textarea name=\"content\" rows=\"24\" cols=\"80\">");

      // Read the file from LittleFS and write it to the HTTP response body
      size_t length = 0;
      do
      {
        char buffer[256];
        length = file.read((uint8_t *)buffer, 256);
        std::string bufferString(buffer, length);
        // htmlEncode handles conversions of < to &lt; so that the form is rendered correctly
        bufferString = htmlEncode(bufferString);
        res->write((uint8_t *)bufferString.c_str(), bufferString.size());
      } while (length > 0);

      // Finalize the form with a submitt button
      res->println("</textarea><br>");
      res->println("<input type=\"submit\" value=\"Save\">");
      res->println("</form>");
    }
    res->println("</body></html>");
  }
  else
  { // method != GET
    // Assume POST request. Contains submitted data.
    res->println("<html><head><title>File Edited</title><head><body><h1>File Edited</h1>");

    // The form is submitted with the x-www-form-urlencoded content type, so we need the
    // HTTPURLEncodedBodyParser to read the fields.
    // Note that the content of the file's content comes from a <textarea>, so we
    // can use the URL encoding here, since no file upload from an <input type="file"
    // is involved.
    HTTPURLEncodedBodyParser parser(req);

    // The bodyparser will consume the request body. That means you can iterate over the
    // fields only ones. For that reason, we need to create variables for all fields that
    // we expect. So when parsing is done, you can process the field values from your
    // temporary variables.
    std::string filename;
    bool savedFile = false;

    // Iterate over the fields from the request body by calling nextField(). This function
    // will update the field name and value of the body parsers. If the last field has been
    // reached, it will return false and the while loop stops.
    while (parser.nextField())
    {
      // Get the field name, so that we can decide what the value is for
      std::string name = parser.getFieldName();

      if (name == "filename")
      {
        // Read the filename from the field's value, add the /public prefix and store it in
        // the filename variable.
        char buf[512];
        size_t readLength = parser.read((byte *)buf, 512);
        filename = std::string("/public/") + std::string(buf, readLength);
      }
      else if (name == "content")
      {
        // Browsers must return the fields in the order that they are placed in
        // the HTML form, so if the broweser behaves correctly, this condition will
        // never be true. We include it for safety reasons.
        if (filename == "")
        {
          res->println("<p>Error: form contained content before filename.</p>");
          break;
        }

        // With parser.read() and parser.endOfField(), we can stream the field content
        // into a buffer. That allows handling arbitrarily-sized field contents. Here,
        // we use it and write the file contents directly to the LittleFS:
        size_t fieldLength = 0;
        File file = LittleFS.open(filename.c_str(), "w");
        savedFile = true;
        while (!parser.endOfField())
        {
          byte buf[512];
          size_t readLength = parser.read(buf, 512);
          file.write(buf, readLength);
          fieldLength += readLength;
        }
        file.close();
        res->printf("<p>Saved %d bytes to %s</p>", int(fieldLength), filename.c_str());
      }
      else
      {
        res->printf("<p>Unexpected field %s</p>", name.c_str());
      }
    }
    if (!savedFile)
    {
      res->println("<p>No file to save...</p>");
    }
    res->println("</body></html>");
  }
}

void handleDirectory(HTTPRequest *req, HTTPResponse *res)
{
  res->println("<html><head><title>File Listing</title><head><body>");

  // We read the LittleFS folder public and render all files to the HTML page:
  File d = LittleFS.open("/public");

  if (!d.isDirectory())
  {
    res->println("<p>No files found.</p>");
  }
  else
  {
    res->println("<h1>File Listing</h1>");
    res->println("<ul>");
    File f = d.openNextFile();
    while (f)
    {
      std::string pathname(f.name());

      // We render a link to /public/... for each file that we find
      res->printf("<li><a href=\"%s\">%s</a>", pathname.c_str(), pathname.c_str());

      if (pathname.rfind(".txt") != std::string::npos)
      {
        // And if the file is a text file, we also include an editor link like
        // /edit?filename=... to open the editor, which is created by handleFormEdit.
        std::string filename = pathname.substr(8); // Remove /public/
        res->printf(" <a href=\"/edit?filename=%s\">[edit]</a>", filename.c_str());
      }
      res->println("</li>");
      f = d.openNextFile();
    }
    res->println("</ul>");
  }
  res->println("</body></html>");
}

void handleFile(HTTPRequest *req, HTTPResponse *res)
{
  std::string filename = req->getRequestString();
  // Check if the file exists
  if (!LittleFS.exists(filename.c_str()))
  {
    // Send "404 Not Found" as response, as the file doesn't seem to exist
    res->setStatusCode(404);
    res->setStatusText("Not found");
    res->println("404 Not Found");
    return;
  }

  File file = LittleFS.open(filename.c_str());

  // Set length
  res->setHeader("Content-Length", httpsserver::intToString(file.size()));

  // Content-Type is guessed using the definition of the contentTypes-table defined above
  int cTypeIdx = 0;
  do
  {
    if (filename.rfind(contentTypes[cTypeIdx][0]) != std::string::npos)
    {
      res->setHeader("Content-Type", contentTypes[cTypeIdx][1]);
      break;
    }
    cTypeIdx += 1;
  } while (strlen(contentTypes[cTypeIdx][0]) > 0);

  // Read the file and write it to the response
  uint8_t buffer[256];
  size_t length = 0;
  do
  {
    length = file.read(buffer, 256);
    res->write(buffer, length);
  } while (length > 0);

  file.close();
}

void handle404(HTTPRequest *req, HTTPResponse *res)
{
  // Discard request body, if we received any
  // We do this, as this is the default node and may also server POST/PUT requests
  req->discardRequestBody();

  // Set the response status
  res->setStatusCode(404);
  res->setStatusText("Not Found");

  // Set content type of the response
  res->setHeader("Content-Type", "text/html");

  // Write a tiny HTML page
  res->println("<!DOCTYPE html>");
  res->println("<html>");
  res->println("<head><title>Not Found</title></head>");
  res->println("<body><h1>404 Not Found</h1><p>The requested resource was not found on this server.</p></body>");
  res->println("</html>");
}
#endif