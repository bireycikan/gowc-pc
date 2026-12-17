fn main() {
    println!("cargo:rerun-if-changed=../res/gowc-launcher.rc");
    println!("cargo:rerun-if-changed=../res/gowc-launcher.ico");
    embed_resource::compile("../res/gowc-launcher.rc", embed_resource::NONE).manifest_required().unwrap();
}
