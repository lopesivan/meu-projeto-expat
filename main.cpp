#include <expat.h>
#include <iostream>
#include <string>

static void XMLCALL
start(void *data, const char *el, const char **attr)
{
    std::cout << "TAG: <" << el << ">";
    for (int i = 0; attr[i]; i += 2)
        std::cout << "  " << attr[i] << "=\"" << attr[i + 1] << "\"";
    std::cout << '\n';
}

static void XMLCALL
end(void *data, const char *el)
{
    std::cout << "END: </" << el << ">\n";
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        std::cout << "Uso: " << argv[0] << " <arquivo.xml>\n";
        return 0;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        std::perror("fopen");
        return 1;
    }

    XML_Parser p = XML_ParserCreate(NULL);
    XML_SetElementHandler(p, start, end);

    char buf[1024];
    int done;
    do {
        size_t len = fread(buf, 1, sizeof(buf), f);
        done = len < sizeof(buf);
        if (XML_Parse(p, buf, len, done) == XML_STATUS_ERROR) {
            std::cerr << "Parse error at line "
                      << XML_GetCurrentLineNumber(p) << ": "
                      << XML_ErrorString(XML_GetErrorCode(p)) << '\n';
            fclose(f);
            XML_ParserFree(p);
            return 1;
        }
    } while (!done);

    fclose(f);
    XML_ParserFree(p);
    std::cout << "Parse concluído com sucesso!\n";
    return 0;
}
