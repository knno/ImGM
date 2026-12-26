import OS from "os";

export function getOSType() {
    switch (OS.platform()) {
        case "win32":
        case "windows":
            return "windows";
        case "darwin":
        case "macos":
            return "macos";
        case "linux":
        case "ubuntu":
        default:
            return "linux";
    }
}
