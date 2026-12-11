#ifndef RNDACCESS_H
#define RNDACCESS_H

// The access of the renderer classes' protected and private sections (TRndRenderable, TRndVisualHint and its
// hint types). Retail mangles those members public in the renderer's own objects (RndFont, FXMeshInstance) and
// with their declared access in the game's objects (GameExec, WpnComHighlight); the X360 PDB keeps both forms
// of each class. A unit outside the renderer compiles with `// flags: /D RND_EXTERNAL`.
#ifdef RND_EXTERNAL
#define RND_PROTECTED protected
#define RND_PRIVATE private
#else
#define RND_PROTECTED public
#define RND_PRIVATE public
#endif

#endif
