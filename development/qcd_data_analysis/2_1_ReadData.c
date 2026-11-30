/*******************************************************************************
*
* File 2_1_ReadData.c
*
* Fills a .txt file with the data inside a .ms.dat file (binary format), 
* reads the name of those from the terminal
* COPY THIS FILE DIRECTLY INTO THE MAIN DIRECTORY
* TO COMPILE WRITE: gcc 2_1_ReadData.c -o READDATA
* TO EXECUTE WRITE: ./READDATA <run_name>.dat <run_name>.txt
*
* Author: Samuele Campaniello
*
*******************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Struct to save the file header info
// in <= nn wilson flow time
// t < tmax physical time
static struct {
   int dn,nn,tmax;
   double eps;
} file_head;


// Function to read the file header info. Used as given.
static void read_file_head(FILE *fdat)
{
    // Declare variables
    int iw;             // Counter (for later checks)
    int istd[3];        // Array for: dn, nn, tmax
    double dstd[1];     // Array for: eps

    // Read the data
    iw=fread(istd, sizeof (int), 3, fdat);         
    iw+=fread(dstd, sizeof (double), 1, fdat);      

    // Save the values in the struct
    file_head.dn = istd[0];
    file_head.nn = istd[1];
    file_head.tmax = istd[2];
    file_head.eps = dstd[0];

    // Check: must have read 4 variables
    if(iw != 4)
    {
        printf("Error in reading header");
        return;
    } 

    return;

}


// Function to read the file info. Used as given.
static void read_data (FILE *fdat, double* sumQ, FILE *fQ)
{
    // Declare variables
	int ir, nn , tmax ;
	int istd[1];
	double dstd[1];
    double time = 0.;

    // Copy useful values from global struct
    nn = file_head.nn ;
	tmax = file_head.tmax ;

    // Loop over time blocks
    for(int i = 0; i < 1001; i++)
    { 
        // Check 
        ir = fread (istd , sizeof(int) , 1 , fdat);     
	    if (ir!=1) { return; }

        // Initialize the sum for every index
        for(int in = 0; in <= nn; in++) { sumQ[in] = 0.; }

        // First unused reading
	    for(int in = 0; in <= nn; in++)
        {
		    for(int t=0; t<tmax; t++)
                { ir += fread(dstd , sizeof(double) , 1 , fdat); }
	    }

        // Second unused reading
	    for(int in = 0; in <= nn; in++) 
        {
		    for(int t=0; t<tmax; t++) 
                { ir += fread(dstd , sizeof(double) , 1 , fdat); }
	    }

        // Third reading, topological charge is given by summing Q over t
	    for(int in = 0; in <= nn; in++) 
        {
		    for(int t=0; t<tmax; t++) 
            {
			    ir += fread(dstd , sizeof(double) , 1 , fdat);
                sumQ[in] += dstd[0];
		    }
            time += 0.1;

            // Print time and sumQ
            fprintf(fQ,"%f\t%f\n", (time-0.1), sumQ[in]);  
	    }

        // Reset time
        time = 0.;      
    }

    return;
}


int main(int argc, char** argv)
{
    // Check if the program was called correctly
    if(argc != 3){
        printf("When calling for the execution of 2_1_ReadData, remember to also write the name of the files to read from and to write in: \n");
        return 1;
    }

    // Declare variables, open files
    int tmax, nn;
    FILE *f1 = fopen(argv[1], "rb");    
    if (f1 == NULL)
    {
        printf("Error opening file f1!\n");
        exit(1);
    }
    FILE *f2 = fopen(argv[2], "w");    
    if (f2 == NULL)
    {
        printf("Error opening file f2!\n");
        exit(1);
    }

    // Read the .dat file head, copy basic data
    read_file_head(f1);
    nn = file_head.nn ;
	tmax = file_head.tmax ;

    // Print values for possible checks
    printf("nn: %d, tmax: %d\n", nn, tmax); 

    // Declare and initialize the sumQ vector
    double* sumQ = malloc((nn+1)*sizeof(double));
    for(int i=0; i <=nn; i++) { sumQ[i] = 0.; }

    // Read and transcribe the .dat file
    read_data(f1, sumQ, f2);  

    // Close the files, free the allocated memory
    free(sumQ);
    fclose(f1);
    fclose(f2);

    exit(0);

}
