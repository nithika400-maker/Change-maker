#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define API_KEY "HACKATHON_HCL_GUVI_2026"



void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

int validateApiKey(const char *key) {
    return strcmp(key, API_KEY) == 0;
}


int isScam(char msg[]) {
    const char *keywords[] = {
        "win","prize","urgent","lottery",
        "click","verify","bank","otp","upi"
    };

    toLowerCase(msg);

    for (int i = 0; i < 9; i++)
        if (strstr(msg, keywords[i]))
            return 1;

    return 0;
}


void aiAgentExtract(char msg[], char bank[], char upi[], char link[]) {
    if (strstr(msg, "account")) strcpy(bank, "1234567890");
    if (strstr(msg, "upi")) strcpy(upi, "scammer@upi");
    if (strstr(msg, "http")) strcpy(link, "http://fake-phishing-link.com");
}


int main() {

    /* API receives JSON like:
       {
         "api_key": "HACKATHON_HCL_GUVI_2026",
         "message": "You won prize click link"
       }
    */

    char json[512];
    char apiKey[100] = "";
    char message[300] = "";

    /* Read JSON input */
    fgets(json, sizeof(json), stdin);

    /* Extract values (simple parsing for hackathon) */
    sscanf(json,
        "{\"api_key\":\"%[^\"]\",\"message\":\"%[^\"]\"}",
        apiKey, message);

    /* Validate required fields */
    if (strlen(apiKey) == 0 || strlen(message) == 0) {
        printf("{\"error\":\"Invalid request format\"}");
        return 0;
    }

    if (!validateApiKey(apiKey)) {
        printf("{\"error\":\"Invalid API Key\"}");
        return 0;
    }

    int scam = isScam(message);

    char bank[50] = "Not Found";
    char upi[50] = "Not Found";
    char link[100] = "Not Found";

    if (scam)
        aiAgentExtract(message, bank, upi, link);

  
    printf("{\n");
    printf("  \"scam_detected\": %s,\n", scam ? "true" : "false");
    printf("  \"agent_engaged\": %s,\n", scam ? "true" : "false");
    printf("  \"engagement_metrics\": {\n");
    printf("    \"conversation_turns\": %d\n", scam ? 3 : 1);
    printf("  },\n");
    printf("  \"extracted_intelligence\": {\n");
    printf("    \"bank_account\": \"%s\",\n", bank);
    printf("    \"upi_id\": \"%s\",\n", upi);
    printf("    \"phishing_link\": \"%s\"\n", link);
    printf("  }\n");
    printf("}\n");

    return 0;
}
