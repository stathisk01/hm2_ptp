#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 64
#define INF 1000000000

// pinakas apostasewn
// gia paradeigma: an distance_matrix[0][1] == 100 tote
// h apostash ths polhs 0 apo thn polh 1 einai 100. episeis tha isxyei
// d_matrix[0][1] == d_matrix[1][0]
int distance_matrix[MAX_CITIES][MAX_CITIES];
//
// pinakas onomatwn polewn (gia na thymamai se poia thesh antistoixei poia polh)
char cities[MAX_CITIES][100];

int city_count = 0;

// epistrefei to index mias polhs. an den yparxei sto cities, thn vazei kai
// epistrefei to kainoyrio index;
int get_city_index(char *city) {
	for (int i = 0; i < city_count; i++) {
		if (strcmp(cities[i], city) == 0) {
			return i;
		}
	}
	strcpy(cities[city_count], city);
	int result = city_count;
	city_count++;
	return result;
}

// gemizei toys pinakes d_matrix kai cities me dedomena apto arxeio
void read_map_data(char *filename) {
	FILE *file = fopen(filename, "r");
	if (!file) {
		fprintf(stderr, "Error opening file: %s\n", filename);
		exit(1);
	}

	char line[256], city1[100], city2[100];
	int distance;
	// diabazei olh thn grammh
	while (fgets(line, sizeof(line), file)) {
		// sscanf: san fscanf alla gia na scannarw apo strings
		// %[^-] : diavazei to string mexri na vrei ton xarakthra '-'
		// %[^:] : antistoixa gia ton ':'
		sscanf(line, "%[^-]-%[^:]: %d", city1, city2, &distance);
		int index1 = get_city_index(city1);
		int index2 = get_city_index(city2);
		distance_matrix[index1][index2] = distance;
		distance_matrix[index2][index1] = distance;
	}
	fclose(file);
}

// ypologizei to kostros mias diadromhs.
// route: pinakas me index polewn. px [1, 5, 7]
// total_cost = distance_matrix[1][5] + distance_matrix[5][7]
int calculate_route_cost(int *route) {
	int total_cost = 0;
	for (int i = 0; i < city_count - 1; i++) {
		int from = route[i];
		int to = route[i + 1];
		total_cost += distance_matrix[from][to];
	}
	return total_cost;
}

// synarthsh h opoia vriskei ton epomeno syndyasmo.
// gia na paroyme olous toys syndyasmoys, ksekiname me [0,1,2, .. n-1]
// kai tha katalhksoyme ston [n-1, n-2, ..,1,0]
// o algorithmos doyleyei vriskontas ton pio deksia arithmo poy einai mikroteros apton epomeno
// toy (index i) kai ton pio deksia arithmo poy einai megalyteros toy prwtoy (index j)
// ta kanei swap kai meta antistrefoyme ola ta stoixeia meta thn thesh i
// px [1,2,3]
/// -> [1,3,2] (oxi reverse afoy yparxei mono ena stoixeio)
/// -> [2,3,1] reverse -> [2, 1, 3]
/// -> [2,3,1] (oxi reverse)
/// -> [3,2,1] reverse -> [3, 1, 2]
/// -> [3,2,1] (oxi reverse)
// synolika tha yparxoyn 3! == 6 syndyasmoi
// empneysmeno apo https://www.geeksforgeeks.org/next-permutation/
int next_permutation(int *array, int n) {
	int i = n - 2;

    // megalytero i opoy isxeyi arr[i] < arr[i+1]k
	while (i >= 0 && array[i] >= array[i + 1]) {
		i--;
	}

    // an to i einai -1 tote o arr einai se fthinoysa kai ara den exw allon syndyasmo
	if (i < 0) {
		return 0; 
	}

    // megalytero j opoy isxyei arr[i] < arr[j]
	int j = n - 1;
	while (array[j] <= array[i]) {
		j--;
	}

    // swap arr[i] kai arr[j]
	int temp = array[i];
	array[i] = array[j];
	array[j] = temp;

    // kanw swap apo thn thesh i+1 kai meta
	int left = i + 1, right = n - 1;
	while (left < right) {
		temp = array[left];
		array[left] = array[right];
		array[right] = temp;
		left++;
		right--;
	}

	return 1; // epityxhs ypologismos epomenoy syndyasmoy 
}

// vriskei kai ektypwnei to kalytero route
void find_best_route() {
	int route[MAX_CITIES], best_route[MAX_CITIES];
	int min_cost = INF;	 // theoroyme to mexri stigmhs elaxisto kostos apeiro
						 // gia na antikatastathei apto prwto

	// arxikopoioyme ton prwto syndyasmo: aplws 0,1,2,3 klp
	for (int i = 0; i < city_count; i++) {
		route[i] = i;
	}

	int cost = calculate_route_cost(route);

    // oso yparxei epomenos syndyasmos
	while (next_permutation(route, city_count)) {
        // ypologizw kostos kai antikathistw an exei mikrotero kostos
		cost = calculate_route_cost(route);
		if (cost < min_cost) {
			min_cost = cost;
			memcpy(best_route, route, sizeof(int) * city_count);
		}
	}

	printf("We will visit the cities in the following order:\n");
	for (int i = 0; i < city_count; i++) {
		printf("%s", cities[best_route[i]]);
		if (i < city_count - 1) {
			printf(" -(%d)-> ", distance_matrix[best_route[i]][best_route[i+1]]);
		}
	}
	printf("\nTotal cost: %d\n", min_cost);
}


int main(int argc, char *argv[]) {
	if (argc != 2) {
		fprintf(stderr, "Usage: ./jabbamaps <filename>\n");
		return 1;
	}

	for (int i = 0; i < MAX_CITIES; i++) {
		for (int j = 0; j < MAX_CITIES; j++) {
			distance_matrix[i][j] = (i == j) ? 0 : INF;
		}
	}

	read_map_data(argv[1]);

	find_best_route();
	return 0;
}

