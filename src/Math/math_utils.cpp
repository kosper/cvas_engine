#include <Math/math_utils.h>

f64 cv_sin(f64 angle) {
	//NOTE: Reduce angle to [-PI/2, PI/2]
	angle = angle - ((i64)(angle / CV_2PI) * CV_2PI);

	if(angle > CV_PI)
		angle -= CV_2PI;	
	else if(angle < -CV_PI)
		angle += CV_2PI;

	if(angle > CV_HALF_PI)
		angle = CV_PI - angle;	
	else if(angle < -CV_HALF_PI)
		angle = -(CV_PI + angle);

	//NOTE: Calculate Taylor series of sin.	
	f64 x2 = angle * angle;	
	f64 x3 = angle * x2;	
	f64 x4 = x3 * x2;	
	f64 x5 = x4 * x2;	
	f64 x6 = x5 * x2;	

	f64 result = angle - x3/6.0 + x4/120.0 - x5/5040.0 + x6/362880.0;

	return result;
}

f64 cv_cos(f64 angle) {
	//NOTE: Reduce angle to [0, PI/2]
	angle = angle - ((i64)(angle / CV_2PI) * CV_2PI);

	if(angle > CV_PI)
		angle -= CV_2PI;	
	else if(angle < -CV_PI)
		angle += CV_2PI;

	angle = angle < 0 ? -angle : angle;

	//NOTE: Calculate if the result should be negative or positive.
	f64 sign = 1.0;
	if (angle > CV_HALF_PI) {
        	angle = CV_PI - angle;
        	sign = -1.0;
    	}

	//NOTE: Calculate Taylor series of cosine.
	f64 x2 = angle * angle;
	f64 x3 = x2 * x2;
	f64 x4 = x3 * x2;
	f64 x5 = x4 * x2;

	f64 result = sign * (1.0 - x2/2.0 + x3/24.0 - x4/720.0 + x5/40320.0);

	return result;
}

CVAS_API f64 cv_tan(f64 angle) {
	return cv_sin(angle)/cv_cos(angle);
}
