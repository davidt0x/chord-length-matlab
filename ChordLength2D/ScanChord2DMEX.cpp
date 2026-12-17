#include "mex.h" 

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <vector>

using namespace std;

void mexFunction(int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) 
{
	bool chord_on, first_zero;
	double * M;
	int dims[2];
	int sx, sy;
    const int *MSIZE;
	
	// If the user didn't pass in at least two points to draw lines between then
	// we have to stop. There is nothing to do.
	if(nrhs < 3)
		mexErrMsgTxt("Usage: ScanChord(M, p0, p1, [ignore_edge_chords=TRUE])");
	
	// If the user specifies a fourth argument this is to indicate whether to
	// include chords that touch the edge of the image boundary or not. This is
	// by default not done.
	bool ignore_edge_chords = true;
	if(nrhs > 3)
	{
		if(!mxIsLogicalScalar(prhs[3]))
			mexErrMsgTxt("ignore_edge_chords should be of type boolean");

		if(!(mxGetLogicals(prhs[3])[0]))
			ignore_edge_chords = false;
	}

	// If the user did not input the sample as unsigned 8bit integer then stop. 
	if(mxGetClassID(prhs[0]) != mxDOUBLE_CLASS)
		mexErrMsgTxt("M should be of type double");

	if(mxGetNumberOfDimensions(prhs[0]) != 2)
		mexErrMsgTxt("M must be a 2D matrix");
    
	// Set the start and end points
	M = (double*)(mxGetData(prhs[0]));
	MSIZE = mxGetDimensions(prhs[0]);
	double *p1 = mxGetPr(prhs[1]);
	double *p2 = mxGetPr(prhs[2]);
	
	// If p0 does not have three coordinates
	if(mxGetN(prhs[1]) != 2 && mxGetM(prhs[1]) != 1)
		 mexErrMsgTxt("First point p0 must be 2D!");
	if(mxGetN(prhs[2]) != 2 && mxGetM(prhs[2]) != 1)
		 mexErrMsgTxt("Second point p1 must be 2D!");
	
	int x1 = (int)floor(p1[0]);     
	int x2 = (int)floor(p2[0]);
    int y1 = (int)floor(p1[1]);     
	int y2 = (int)floor(p2[1]);

	/*
	if(x1 < 1 || x1 > MSIZE[0] || x2 < 1 || x2 > MSIZE[0])
		mexErrMsgTxt("Point must be inside image boundaries");	
	if(y1 < 1 || y1 > MSIZE[1] || y2 < 1 || y2 > MSIZE[1])
		mexErrMsgTxt("Point must be inside image boundaries");
	*/
	
    // delta is Length in each plane
    int dx = (x2 - x1);
    int dy = (y2 - y1);

	// A vector to store the list of valid chords we find
	vector<int> chords;

	// Below is the bresenham line drawing algorithm.
	int x,y,dx1,dy1,px,py,xe,ye,i, fx, fy;
 	
 	dx1=abs(dx);
 	dy1=abs(dy);
 	px=2*dy1-dx1;
 	py=2*dx1-dy1;

	int numchords = 0;
	chord_on = false;
	first_zero = !ignore_edge_chords;

 	if(dy1<=dx1)
 	{
  		if(dx>=0)
  		{
   			x=x1;
   			y=y1;
   			xe=x2;
  		}
  		else
  		{
   			x=x2;
   			y=y2;
   			xe=x1;
  		}
  
  		// Draw first pixel
	  	for(i=0;x<xe;i++)
	  	{
			
			if(x > 0 && x < MSIZE[0] && y > 0 && y < MSIZE[1])
			{
				fx = x; fy = y;
				// If we haven't started a chord yet, and this pixel is a 1, and we have encoutered our first
				// zero so this isn't an edge chord. Start the chord!
				if(!chord_on && M[MSIZE[0] * (y-1) + (x - 1)] == 1 && first_zero)
				{	
					chord_on = true;
					sx = x; sy = y;
				}

				// We have found the end of a chord, record it
				if(chord_on && M[MSIZE[0] * (y-1) + (x - 1)] == 0 && first_zero)
				{
					chord_on = false;
					chords.push_back(sqrt((double)((sx - x)*(sx - x) + (sy - y)*(sy - y))));
					numchords++;		
				}
				
				// If we have not encountered a zero yet than this cant be a chord. We don't 
				// use chords that start on the edge
				if(!first_zero && M[MSIZE[0] * (y-1) + (x - 1)] == 0)
					first_zero = true;
			}
			
	   		x=x+1;
	   		if(px<0)
	   		{
	    		px=px+2*dy1;
	   		}
	   		else
	   		{
	    		if((dx<0 && dy<0) || (dx>0 && dy>0))
	    			y=y+1;
	    		else
	    			y=y-1;
	    		px=px+2*(dy1-dx1);
	   		}

	  	}
 	}
 	else
 	{
  		if(dy>=0)
  		{
   			x=x1;
   			y=y1;
   			ye=y2;
  		}
  		else
  		{
   			x=x2;
   			y=y2;
   			ye=y1;
  		}

  		for(i=0;y<ye;i++)
  		{

			if(x > 0 && x < MSIZE[0] && y > 0 && y < MSIZE[1])
			{
				fx = x; fy = y;
				// If we haven't started a chord yet, and this pixel is a 1, and we have encoutered our first
				// zero so this isn't an edge chord. Start the chord!
				if(!chord_on && M[MSIZE[0] * (y-1) + (x - 1)] == 1 && first_zero)
				{	
					chord_on = true;
					sx = x; sy = y;
				}

				// We have found the end of a chord, record it
				if(chord_on && M[MSIZE[0] * (y-1) + (x - 1)] == 0 && first_zero)
				{
					chord_on = false;
					chords.push_back(sqrt((double)((sx - x)*(sx - x) + (sy - y)*(sy - y))));
					numchords++;		
				}
				
				// If we have not encountered a zero yet than this cant be a chord. We don't 
				// use chords that start on the edge
				if(!first_zero && M[MSIZE[0] * (y-1) + (x - 1)] == 0)
					first_zero = true;
			}

   			y=y+1;
   			if(py<=0)
    			py=py+2*dx1;
   			else
   			{
    			if((dx<0 && dy<0) || (dx>0 && dy>0))
     				x=x+1;
    			else
    				x=x-1;
    			py=py+2*(dx1-dy1);
   			}
			
  		}
 	}

	// If we were on a chord and never encountered a zero before reaching the edge of
	// the image and we are not ignoring chords, this is a chord!
	if(chord_on && !ignore_edge_chords)
	{
		chords.push_back(sqrt((double)((sx - fx)*(sx - fx) + (sy - fy)*(sy - fy))));
		numchords++;		
	}

//	plhs[0] = mxCreateNumericArray(2,MSIZE,mxDOUBLE_CLASS, mxREAL);
//	double * Mout = mxGetPr(plhs[0]);
//	memcpy(Mout, M, sizeof(double)*MSIZE[0]*MSIZE[1]);

	dims[0] = 1;
	dims[1] = chords.size();
	plhs[0] = mxCreateNumericArray(2,dims,mxDOUBLE_CLASS,mxREAL);
	double *d = mxGetPr(plhs[0]);
	for(int i=0;i<dims[1];i++)
		d[i] = (double)chords[i];

} 