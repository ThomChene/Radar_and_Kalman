#include "../../Matrix/fonctions_matrix.h"
#include "../fonctions_system.h"
Matrix system_initial(unsigned size_vector, char type_law)
{
    Matrix S = Matrix(size_vector,1,type_law);
    return S;
}