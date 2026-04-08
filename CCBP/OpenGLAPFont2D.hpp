//---------------------------------------------------------------------------
#ifndef OpenGLAPFont2DH
#define OpenGLAPFont2DH
//---------------------------------------------------------------------------
// My includes
#include <gl\gl.h>
#include <gl\glu.h>
//---------------------------------------------------------------------------
class OpenGLAPFont2D
{
       public:
                                OpenGLAPFont2D()
                                 {
                                 }
                                ~OpenGLAPFont2D()
                                 {
                                  glDeleteLists(ListBase,NumGylph);
                                 }
                    int                   FirstGylph;
                    int                   NumGylph;
                    int                   ListBase;
       private:
      friend class TOpenGLAPPanel;
};

//---------------------------------------------------------------------------
#endif
//---------------------------------------------------------------------------
