#include <curl/curl.h>
#include <stdlib.h>
#include <string.h>

static int g_dummy_handle;

CURL *curl_easy_init(void) {
    return (CURL *)&g_dummy_handle;
}

void curl_easy_cleanup(CURL *handle) {
    (void)handle;
}

CURLcode curl_easy_setopt(CURL *handle, CURLoption option, ...) {
    (void)handle;
    (void)option;
    return CURLE_OK;
}

CURLcode curl_easy_perform(CURL *handle) {
    (void)handle;
    return CURLE_COULDNT_CONNECT;
}

CURLcode curl_easy_getinfo(CURL *handle, CURLINFO info, ...) {
    (void)handle;
    (void)info;
    return CURLE_OK;
}

const char *curl_easy_strerror(CURLcode code) {
    (void)code;
    return "networking disabled in this build";
}

struct curl_slist *curl_slist_append(struct curl_slist *list, const char *str) {
    struct curl_slist *node = (struct curl_slist *)calloc(1, sizeof(*node));
    struct curl_slist *tail;
    if (!node) {
        return list;
    }
    if (str) {
        size_t len = strlen(str);
        node->data = (char *)malloc(len + 1);
        if (node->data) {
            memcpy(node->data, str, len + 1);
        }
    }
    if (!list) {
        return node;
    }
    tail = list;
    while (tail->next) {
        tail = tail->next;
    }
    tail->next = node;
    return list;
}

void curl_slist_free_all(struct curl_slist *list) {
    while (list) {
        struct curl_slist *next = list->next;
        free(list->data);
        free(list);
        list = next;
    }
}
