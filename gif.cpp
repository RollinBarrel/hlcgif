#define HL_NAME(n) cgif_##n
#include <hl.h>

#include <cgif.h>

#define GIFINST _ABSTRACT(GifInst)

class GifInst {
public:
    CGIF* gif;
    size_t dataLength;
    size_t dataSize;
    unsigned char* data;

    GifInst() {
        dataLength = 0;
        dataSize = 1024 * 1024 * 16;
        data = (unsigned char*)malloc(dataSize);
    }
    ~GifInst() {
        free(data);
    }
};

int writeGif(void* pContext, const uint8_t* pData, const size_t numBytes) {
    GifInst* inst = (GifInst*)pContext;
    while (inst->dataLength + numBytes > inst->dataSize) {
        inst->dataSize *= 2;
        void* data = malloc(inst->dataSize);
        memcpy(data, inst->data, inst->dataLength);
        free(inst->data);
        inst->data = (unsigned char*)data;
    }
    memcpy(&inst->data[inst->dataLength], pData, numBytes);
    inst->dataLength += numBytes;
    return 0;
}

inline unsigned char getColor(unsigned char* table, unsigned char r, unsigned char g, unsigned char b, int& colorCount) {
    // table[0] is reserved for transparency
    int pos = 3;
    if (colorCount < 256) {
        for (int i = 1; i < colorCount; ++i) {
            unsigned char tr = table[pos++];
            unsigned char tg = table[pos++];
            unsigned char tb = table[pos++];
            if (tr == r && tg == g && tb == b)
                return i;
        }
    } else {
        int closestDiff = 256 * 3;
        int closestIndex = 0;
        for (int i = 1; i < colorCount; ++i) {
            unsigned char tr = table[pos++];
            unsigned char tg = table[pos++];
            unsigned char tb = table[pos++];
            if (tr == r && tg == g && tb == b)
                return i;
            int diff = abs(tr - r) + abs(tg - g) + abs(tb - b);
            if (diff < closestDiff) {
                closestDiff = diff;
                closestIndex = i;
            }
        }
        return closestIndex;
    }

    pos = colorCount * 3;
    table[pos++] = r;
    table[pos++] = g;
    table[pos++] = b;
    return colorCount++;
}

HL_PRIM GifInst* HL_NAME(create)() {
    GifInst* inst = new GifInst();

    CGIF_Config config = {};
    config.width = 600;
    config.height = 338;
    config.attrFlags = CGIF_ATTR_IS_ANIMATED | CGIF_ATTR_NO_GLOBAL_TABLE;
    config.pWriteFn = writeGif;
    config.pContext = inst;
    
    CGIF* gif = cgif_newgif(&config);
    inst->gif = gif;

    return inst;
}
DEFINE_PRIM(GIFINST, create, _NO_ARG);

HL_PRIM void HL_NAME(push_frame)(GifInst* inst, char* pixels) {
    unsigned char* table = (unsigned char*)malloc(3 * 256);
    memset(table, 0, 6);
    unsigned char* frame = (unsigned char*)malloc(600 * 338);
    
    int colorCount = 2;
    int j = 0;
    for (int i = 0; i < 338 * 600; ++i) {
        unsigned char r = pixels[j++];
        unsigned char g = pixels[j++];
        unsigned char b = pixels[j++];
        ++j;
        frame[i] = getColor(table, r, g, b, colorCount);
    }

    CGIF_FrameConfig config = {};
    config.pLocalPalette = table;
    config.numLocalPaletteEntries = colorCount;
    config.pImageData = frame;
    config.attrFlags = CGIF_FRAME_ATTR_USE_LOCAL_TABLE | CGIF_FRAME_ATTR_HAS_SET_TRANS;
    config.genFlags = CGIF_FRAME_GEN_USE_TRANSPARENCY | CGIF_FRAME_GEN_USE_DIFF_WINDOW;
    config.delay = 3;
    
    int res = cgif_addframe(inst->gif, &config);
    if (res != 0) {
        throw res;
    }

    free(table);
    free(frame);
}
DEFINE_PRIM(_VOID, push_frame, GIFINST _BYTES);

HL_PRIM vbyte* HL_NAME(finish)(GifInst* inst, int* size) {
    cgif_close(inst->gif);

    vbyte* data = hl_alloc_bytes(inst->dataLength);
    *size = inst->dataLength;
    memcpy(data, inst->data, inst->dataLength);
    delete inst;

    return data;
}
DEFINE_PRIM(_BYTES, finish, GIFINST _REF(_I32));