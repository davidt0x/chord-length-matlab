#include "mex.h" 

#include <cmath>
#include <vector>

using namespace std;

// This code extracts all the chords (continuous runs of non-zero pixels)
// from an image. It only extracts those chords along the vertical direction.
void mexFunction(int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) 
{
	// If the user didn't pass in at least two points to draw lines between then
	// we have to stop. There is nothing to do.
	if(nrhs < 1)
		 mexErrMsgTxt("Usage: GetChordsVertical(M, [ignore_edge_chords])");
	
	// If the user did not input the sample as unsigned 8bit integer then stop. 
	if(mxGetClassID(prhs[0]) != mxDOUBLE_CLASS)
		mexErrMsgTxt("M should be of type double");

	if(mxGetNumberOfDimensions(prhs[0]) != 2)
		mexErrMsgTxt("M must be a 2D matrix");
    
	// If the user specifies a second argument this is to indicate whether to
	// include chords that touch the edge of the image boundary or not. This is
	// by default not done.
	bool ignore_edge_chords = true;
	if(nrhs > 1)
	{
		if(!mxIsLogicalScalar(prhs[1]))
			mexErrMsgTxt("ignore_edge_chords should be of type boolean");

		if(!(mxGetLogicals(prhs[1])[0]))
			ignore_edge_chords = false;
		
	}
			
	// Set the start and end points
	double *M = mxGetPr(prhs[0]);
	const int *MSIZE = mxGetDimensions(prhs[0]);

	// A vector to store the list of valid chords we find
	vector<int> chords;

	// A boolean to specify if we are currently on a chord or not
	bool chord_on = false;

	// The start of the current chord
	int chord_start = 0;

	// A boolean to specify whether we have seen our first zero in 
	// this column or not. We need this so we can throw away chords
	// that begin at the edge of the structure.
	bool first_zero;

	// Loop through the columns of M
	for(int j=0;j<MSIZE[1];j++)
	{
		// Starting a new column, turn of chord on flag.
		chord_on = false;

		// We are starting a new column, if we are not ignoring edge chords
		// then just set first zero to true so we wont skip the first chord 
		// we find.
		if(!ignore_edge_chords)
			first_zero = true;
		else
			first_zero = false;

		int i;
		for(i=0;i<MSIZE[0];i++)
		{

			// Is this the start of a chord? 
			if(!chord_on && M[i+j*MSIZE[0]] > 0 && first_zero)
			{
				chord_on = true;
				chord_start = i;
			}

			// We have reached the end of a chord
			if(chord_on && M[i+j*MSIZE[0]] == 0 && first_zero)
			{
				chord_on = false;
				chords.push_back(i-chord_start);
			}

			// If we have not encountered a zero yet than this cant be a chord. We don't 
			// use chords that start on the edge
			if(!first_zero && M[i+j*MSIZE[0]] == 0)
				first_zero = true;
		}

		// If we were on a chord and never encountered a zero before reaching the edge of
		// the image and we are not ignoring chords, this is a chord!
		if(chord_on && !ignore_edge_chords)
		{
			chords.push_back(i-chord_start);
		}
	}

	// Lets copy our chord vector to a double vector and return
	int dims[2]; 
	dims[0] = 1;
	dims[1] = chords.size();
	plhs[0] = mxCreateNumericArray(2,dims,mxDOUBLE_CLASS,mxREAL);
	double *d = mxGetPr(plhs[0]);
	for(int i=0;i<dims[1];i++)
		d[i] = (double)chords[i];

}