//---------------------------------------------------------------------------
#ifndef OpenGLAPFont3DH
#define OpenGLAPFont3DH
//---------------------------------------------------------------------------
// My includes
#include <gl\gl.h>
#include <gl\glu.h>
//---------------------------------------------------------------------------
class OpenGLAPFont3D
{
       public:
                                OpenGLAPFont3D()
                                {
                                 GlyphMetrics= NULL;
                                }
                               ~OpenGLAPFont3D()
                               {
                                delete[] GlyphMetrics;
                                glDeleteLists(ListBase,NumGylph);
                               }
                    int                   FirstGylph;
                    int                   NumGylph;
                    int                   ListBase;
                    float                 Extrusion;
                    GLYPHMETRICSFLOAT   * GlyphMetrics;
       private:
      friend class TOpenGLPanel;
};

//---------------------------------------------------------------------------
#endif
//---------------------------------------------------------------------------
