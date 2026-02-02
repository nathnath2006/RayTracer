#include "light.h"

//Constructor and destructor
Ray::light::light() {

}

Ray::light::~light() {

}

//Public functions
bool Ray::light::Illumination(const Vector<double> &intPoint, const Vector<double> &localNormal, const std::vector<std::shared_ptr<Object> > &ObjectList, const std::shared_ptr<Object> &currentObject, Vector<double> &color, double &intensity) {
    return false;
}
