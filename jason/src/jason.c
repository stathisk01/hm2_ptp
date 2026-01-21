#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "neurolib.h"

#define MAX_FILE_SIZE 1024 * 1024

#include <ctype.h>
#include <stdio.h>
#include <string.h>

// dhlwnw synarthseis prwta giati h mia kalei thn allh
int parseValue(const char *json, int *index);
int parseObject(const char *json, int *index);
int parseArray(const char *json, int *index);
int parseString(const char *json, int *index);
int parseNumber(const char *json, int *index);
int parseTrue(const char *json, int *index);
int parseFalse(const char *json, int *index);
int parseNull(const char *json, int *index);
void skipWhitespace(const char *json, int *index);

// flags gia anixneysh toy content
int is_in_choices_flag = 0, is_in_first_choice_flag = 0, is_in_message_flag = 0,
	is_in_content_flag = 0;

// gia na vroyme to choices[0].message.content:
// 1. prepei na anixneysoyme pote eimaste se ena array poy antistoixei se key
// "choices"
// 2. meta prepei oso eimaste sto PRWTO value toy array
// 3. na vroyme an antistoixei object se key message
// 4. kai meta na eimaste se string poy antistoixei se key "content"

char content[10000] = {0};
char last_string_read[10000] = {0};

// epistrefei 1 an einai valid.
int is_valid_json_format(const char *json) {
	// elegxos gia NULL
	if (json == NULL) {
		return 0;
	}

	// metrhths theshs. tha dinw thn dieythynsh toy stis ypoloipes synarthseis
	// etsi wste na mporoyn oles oi synarthseis na allaksoyn thn thesh
	// (gia na apofygw na to kanw global)
	int i = 0;

	skipWhitespace(json, &i);

	// ksekinaw na diavazw ta prwta agkistra. an epistrepsei 0, tote kapoios
	// elegxos apetyxe -> invalid
	if (!parseValue(json, &i)) {
		return 0;  // invalid
	}

	// skipparw whitespace sto telos
	skipWhitespace(json, &i);

	// an afoy skipparw whitespace den eimai sto telos, tote invalid
	if (json[i] != '\0') {
		return 0;
	}

	// an den exoyme epistrepsei invalid, tote valid
	return 1;
}

// gia otan to epomeno stoixeio poy perimenw einai {}, [], "", true-false, null
// h arithmos xrhsimopoieitai gia na dialeksei thn katallhlh logikh anixneyshs
int parseValue(const char *json, int *index) {
	skipWhitespace(json, index);

	char c = json[*index];
	if (c == '{') {
		return parseObject(json, index);
	} else if (c == '[') {
		return parseArray(json, index);
	} else if (c == '"') {
		return parseString(json, index);
	} else if (c == 't') {
		return parseTrue(json, index);
	} else if (c == 'f') {
		return parseFalse(json, index);
	} else if (c == 'n') {
		return parseNull(json, index);
	} else if (c == '-' || isdigit((unsigned char)c)) {
		return parseNumber(json, index);
	}

	return 0;
}

int parseObject(const char *json, int *index) {
	// invalid giati ta objects ksekinane me {
	if (json[*index] != '{') {
		return 0;
	}
	(*index)++;

	skipWhitespace(json, index);

	// valid logw {} (keno)
	if (json[*index] == '}') {
		(*index)++;
		return 1;
	}

	// gia oso exw key-value pairs
	while (1) {
		// ksekinaw diavazwnas to key, prepei na einai mesa se ""
		if (!parseString(json, index)) {
			return 0;
		}

		// an to key einai choices
		if (strcmp("choices", last_string_read) == 0) {
			is_in_choices_flag = 1;
		}

		// an to key einai message kai eimai sto prwto stoixeio toy choices
		if (strcmp("message", last_string_read) == 0) {
			is_in_message_flag = 1;
		}

		// an to key einai content kai eimai sto message
		if (strcmp("content", last_string_read) == 0) {
			is_in_content_flag = 1;
		}

		skipWhitespace(json, index);

		// akyro epeidh den exei : meta apto key
		if (json[*index] != ':') {
			return 0;
		}

		// an exei : proxwraw
		(*index)++;

		skipWhitespace(json, index);

		// to value mporei na einai otidhpote: {}, [], ""..
		if (!parseValue(json, index)) {
			return 0;
		}

		// afoy parw to value den eimai pleon sto message
		is_in_message_flag = 0;
		is_in_content_flag = 0;

		skipWhitespace(json, index);

		// an meta to value exw }, tote telos
		if (json[*index] == '}') {
			(*index)++;
			return 1;
		}

		// an meta to value den exw } kai den exw komma, tote invalid
		if (json[*index] != ',') {
			return 0;
		}

		// an exw komma to prospernaw
		(*index)++;
		skipWhitespace(json, index);
	}

	return 0;
}

// dexetai values mesa se [] xwrismena me komma
int parseArray(const char *json, int *index) {
	// invalid gt arrays ksekinane me [
	if (json[*index] != '[') {
		return 0;
	}
	// ksekinaei me [ ara proxwraw
	(*index)++;

	skipWhitespace(json, index);

	// valid logw [] (keno array)
	if (json[*index] == ']') {
		(*index)++;
		return 1;
	}
	// an eimai se array me key choices
	if (is_in_choices_flag) is_in_first_choice_flag = 1;

	// ksekinaw na diavazw ta values
	while (1) {
		// an den einai egkyro value tote invalid array
		if (!parseValue(json, index)) {
			return 0;
		}
		// clear ta flags meta apo to prwto value
		is_in_first_choice_flag = 0;
		is_in_choices_flag = 0;

		skipWhitespace(json, index);

		// telos array
		if (json[*index] == ']') {
			(*index)++;
			return 1;
		}

		// an dw komma perimenw kiallo value
		// an den einai to telos kai den dw komma, invalid array
		if (json[*index] != ',') {
			return 0;
		}
		(*index)++;
		skipWhitespace(json, index);
	}
	return 0;
}

// desetai string
int parseString(const char *json, int *index) {
	// an den einai " tote invalid
	if (json[*index] != '"') {
		return 0;
	}
	(*index)++;
	// kanw clear to teleytaio string poy diavasthke
	for (int i = 0; i < 10000; i++) last_string_read[i] = 0;

	while (1) {
		char c = json[*index];

		// an c == 0 ftasame sto telos toy arxeioy xwris na kleisoyme to string
		if (c == '\0') {
			return 0;
		}

		if (c == '"') {
			(*index)++;
			// an eimai sto content
			if (is_in_content_flag) {
				strcpy(content, last_string_read);
			}
			return 1;
		}
		// vazw ton xarakthra sthn teleytaia thesh toy proswrinoy string
		last_string_read[strlen(last_string_read)] = c;

		(*index)++;
	}
	return 0;
}

// ftiaxnoyme arithmo
int parseNumber(const char *json, int *index) {
	// o arithmos mporei na ksekinaei me -
	if (json[*index] == '-') {
		(*index)++;
	}

	// an den enai pshfio tote invalid number
	if (!isdigit((unsigned char)json[*index])) {
		return 0;
	}

	// oso exw pshfia proxwraw
	while (isdigit((unsigned char)json[*index])) {
		(*index)++;
	}

	return 1;
}

// dexetai true
int parseTrue(const char *json, int *index) {
	// an mprosta moy exw "true" tote valid
	if (strncmp(&json[*index], "true", 4) == 0) {
		(*index) += 4;
		return 1;
	}

	return 0;
}

// dexetai false
int parseFalse(const char *json, int *index) {
	if (strncmp(&json[*index], "false", 5) == 0) {
		(*index) += 5;
		return 1;
	}
	return 0;
}

// dexetai null
int parseNull(const char *json, int *index) {
	if (strncmp(&json[*index], "null", 4) == 0) {
		(*index) += 4;
		return 1;
	}
	return 0;
}

// oso vlepei kenoys xarakthres, proxwraei
void skipWhitespace(const char *json, int *index) {
	while (isspace((unsigned char)json[*index])) {
		(*index)++;
	}
}

// kaleitai otan kanoyme extract
void handle_extract_mode(const char *filename) {
	FILE *file = fopen(filename, "r");
    // elegxos anoigmatos arxeioy
	if (!file) {
		fprintf(stderr, "Error opening file: %s\n", filename);
		exit(1);
	}

	char *data = (char *)malloc(MAX_FILE_SIZE);
    // elegxos malloc
	if (!data) {
		fprintf(stderr, "Memory allocation failed\n");
		fclose(file);
		exit(1);
	}
    // diavazw olo to arxeio me thn mia
	int bytesRead = fread(data, 1, MAX_FILE_SIZE, file);
	fclose(file);

    // einai keno?
	if (bytesRead == 0) {
		fprintf(stderr, "File is empty or read failed\n");
		free(data);
		exit(1);
	}

    // vazw sto telos to mhden
	data[bytesRead] = '\0';

    // h is_valid_json epistrefei 1 an einai egkyro to
    // format kai apothikeyei to content toy message
    // ston global pinaka content
	if (!is_valid_json_format(data)) {
		fprintf(stderr, "Invalid JSON format\n");
		free(data);
		exit(1);
	}
	printf("%s\n", content);
	free(data);
}

void handle_bot_mode() {
    neurosym_init();
    
    char prompt[10000];
    while(1){
        printf("What would you like to know? ");
        // oso den patame Ctrl-Z h Ctrl-D
        if(scanf(" %[^\n]", prompt) != EOF){
            char *resp = response(prompt);
            // kanoyme parse to response
            is_valid_json_format(resp);
            
            // h synarthsh apothikeyse ston global pinaka
            // content to periexomeno ths apanthshs
            
            printf("%s\n", content);
            free(resp);
        } else {
            break;
        }
    }
    printf("Terminating\n");
}

int main(int argc, char *argv[]) {
    // swsth xrhsh
	if (argc < 2) {
		fprintf(stderr, "Usage: ./jason --extract <filename> | --bot\n");
		return 1;
	}

    // kaloyme katallhlh synarthsh
	if (strcmp(argv[1], "--extract") == 0) {
		if (argc != 3) {
			fprintf(stderr, "Usage: ./jason --extract <filename>\n");
			return 1;
		}
		handle_extract_mode(argv[2]);
	} else if (strcmp(argv[1], "--bot") == 0) {
		handle_bot_mode();
	} else {
		fprintf(stderr, "Invalid option. Use --extract <filename> or --bot\n");
		return 1;
	}

	return 0;
}
