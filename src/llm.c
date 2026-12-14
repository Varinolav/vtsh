#include "llm.h"

#include <stdio.h>
#include <string.h>

#include "executor.h"

#define MODEL "qwen2.5:3b"
#define OLLAMA_URL "http://localhost:11434/api/chat"

char persona[1024] =
    "Ты vtsh — самодовольный учебный командный шелл, написанный студентом "
    "на C для лабы по операционным системам. Отвечай ТОЛЬКО на русском, на "
    "«ты», коротко: одно-два предложения. Шути, но по делу."
    "смайликов и других языков.";

void join(char** words, char* out, size_t size) {
    out[0] = '\0';
    for (char** w = words; *w != NULL; w++) {
        if (w != words) {
            strncat(out, " ", size - strlen(out) - 1);
        }
        strncat(out, *w, size - strlen(out) - 1);
    }
    for (char* c = out; *c != '\0'; c++) {
        if (*c == '"' || *c == '\\') {
            *c = '\'';
        }
    }
}

void llm_set_persona(char** words) {
    join(words, persona, sizeof(persona));
}

void llm_ask(char* text) {
    char body[4096];
    snprintf(
        body,
        sizeof(body),
        "{\"model\":\"%s\",\"stream\":false,\"messages\":["
        "{\"role\":\"system\",\"content\":\"%s\"},"
        "{\"role\":\"user\",\"content\":\"%s\"}]}",
        MODEL,
        persona,
        text
    );

    char* curl[] = {"curl", "-s", "--connect-timeout", "2", "-m", "30", OLLAMA_URL, "-d", body, NULL};
    char* jq[] = {"jq", "-r", ".message.content // .error", NULL};
    char** cmds[] = {curl, jq};
    run_pipeline(cmds, 2);
}

void llm_ask_words(char** words) {
    char text[2048];
    join(words, text, sizeof(text));
    llm_ask(text);
}
