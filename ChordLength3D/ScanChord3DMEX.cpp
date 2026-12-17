#include "mex.h" 

#include <math.h>
#include <stdio.h>
#include <string.h>

void mexFunction(int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) 
{
	double *p0, *p1;
	int x0, x1, y0, y1, z0, z1, tmp, delta_x, delta_y, delta_z, 
		drift_xy, drift_xz, step_x, step_y, step_z, 
		x, y, z, ii, cx, cy, cz, linelength, 
		numchords, sx, sy, sz;
	double * chords;
	bool swap_xy, swap_xz, chord_on, first_zero;
	unsigned char * M;
	int dims[2];
    const int *MSIZE;
	
	// If the user didn't pass in at least two points to draw lines between then
	// we have to stop. There is nothing to do.
	if(nrhs < 3)
		 mexErrMsgTxt("Usage: ScanChord(M, p0, p1)");
	
	// If the user did not input the sample as unsigned 8bit integer then stop. 
	if(mxGetClassID(prhs[0]) != mxUINT8_CLASS)
		mexErrMsgTxt("M should be of type uint8");

	if(mxGetNumberOfDimensions(prhs[0]) != 3)
		mexErrMsgTxt("M must be a 3D matrix");
    
	// Set the start and end points
	M = (unsigned char *)mxGetData(prhs[0]);
	MSIZE = mxGetDimensions(prhs[0]);
	p0 = mxGetPr(prhs[1]);
	p1 = mxGetPr(prhs[2]);
	
	// If p0 does not have three coordinates
	if(mxGetN(prhs[1]) != 3 && mxGetM(prhs[1]) != 3)
		 mexErrMsgTxt("First point p0 must be 3D!");
	if(mxGetN(prhs[2]) != 3 && mxGetM(prhs[2]) != 3)
		 mexErrMsgTxt("Second point p1 must be 3D!");
	
	x0 = (int)floor(p0[0]);     
	x1 = (int)floor(p1[0]);
    y0 = (int)floor(p0[1]);     
	y1 = (int)floor(p1[1]);
    z0 = (int)floor(p0[2]);     
	z1 = (int)floor(p1[2]);
    
    // 'steep' xy Line, make longest delta x plane  
    swap_xy = abs(y1 - y0) > abs(x1 - x0);
    if(swap_xy)
	{
		tmp = x0;
		x0 = y0;
		y0 = tmp;
		
		tmp = x1;
		x1 = y1;
		y1 = tmp;
    }
                
    // do same for xz
    swap_xz = abs(z1 - z0) > abs(x1 - x0);  
    if(swap_xz)
	{
		tmp = x0;
		x0 = z0;
		z0 = tmp;
		
		tmp = x1;
		x1 = z1;
		z1 = tmp;	
	}
	
    // delta is Length in each plane
    delta_x = abs(x1 - x0);
    delta_y = abs(y1 - y0);
    delta_z = abs(z1 - z0);
    
    // drift controls when to step in 'shallow' planes
    // starting value keeps Line centred
    drift_xy = delta_x / 2;
    drift_xz = delta_x / 2;
    
    // direction of line
    step_x = 1;  if (x0 > x1) step_x = -1;
    step_y = 1;  if (y0 > y1) step_y = -1;
    step_z = 1;  if (z0 > z1) step_z = -1;
    
    // starting point
    y = y0;
    z = z0;
    
    // step through longest delta (which we have swapped to x)
    // pixels = zeros(length(x0:step_x:x1), 3);
    
	linelength = (int)(ceil(sqrt((double)((x1 - x0)*(x1 - x0) + (y1 - y0)*(y1 - y0) + (z1 - z0)*(z1 - z0)))) + 1.0);
	
	// Make an array that holds the chord lengths we find. Make sure it
	// is large enough by allocating the total number of pixels in the 
	// line, this will be way big enough.
	chords = (double *)malloc(sizeof(double)*linelength);

	ii = 0;
	numchords = 0;
	chord_on = false;
	first_zero = false;
    for (x = x0; true; x+=step_x)
    {    
		if(step_x == 1 && x > x1)
			break;
		else if(step_x == -1 && x < x1)
			break;
	
        // copy position
        cx = x;    cy = y;    cz = z;

        // unswap (in reverse)
        if(swap_xz)
		{
			tmp = cx; cx = cz; cz = tmp;
		}
        if(swap_xy)
        {
			tmp = cx; cx = cy; cy = tmp;
		}
        // passes through this point
        //mexPrintf("[%d, %d, %d]\n", cx, cy, cz);
        
		if(cx < 1 || cx > MSIZE[0])
			break;
		if(cy < 1 || cy > MSIZE[1])
			break;
		if(cz < 1 || cz > MSIZE[2])
			break;
						
		if(!chord_on && M[(cx-1)+(cy-1)*MSIZE[0]+(cz-1)*MSIZE[0]*MSIZE[1]] == 1 && first_zero)
		{	
			chord_on = true;
			sx = cx; sy = cy; sz = cz;
		}
		// We have found the end of a chord, record it
		if(chord_on && M[(cx-1)+(cy-1)*MSIZE[0]+(cz-1)*MSIZE[0]*MSIZE[1]] == 0 && first_zero)
		{
			chord_on = false;
			chords[numchords] = sqrt((double)((sx - cx)*(sx - cx) + (sy - cy)*(sy - cy) + (sz - cz)*(sz - cz)));
			numchords++;		
		}
		
		// If we have not encountered a zero yet than this cant be a chord. We don't 
		// use chords that start on the edge
		if(!first_zero && M[(cx-1)+(cy-1)*MSIZE[0]+(cz-1)*MSIZE[0]*MSIZE[1]] == 0)
			first_zero = true;
		
		
        // update progress in other planes
        drift_xy = drift_xy - delta_y;
        drift_xz = drift_xz - delta_z;

        // step in y plane
        if(drift_xy < 0) 
		{
			y = y + step_y;
            drift_xy = drift_xy + delta_x;
        }
		
        // same in z
        if(drift_xz < 0) 
		{
			z = z + step_z;
            drift_xz = drift_xz + delta_x;
        }
        
        ii++;
        
    }

	if(numchords == 0)
	{
		numchords = 1;
		chords[0] = -1;
	}
	
	dims[0] = numchords;
	dims[1] = 1;
	plhs[0] = mxCreateNumericArray(2,dims,mxDOUBLE_CLASS, mxREAL);
	memcpy(mxGetPr(plhs[0]), chords, sizeof(double)*numchords);
	
	free(chords);
	
} 
