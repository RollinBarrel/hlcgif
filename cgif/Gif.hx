package cgif;

typedef GifInst = hl.Abstract<"GifInst">;

@:hlNative("cgif")
class Gif {
    public static function create():GifInst return null;
    public static function pushFrame(inst:GifInst, pixels:hl.Bytes):Void {}
    public static function finish(inst:GifInst, size:hl.Ref<Int>):hl.Bytes return null;
}
