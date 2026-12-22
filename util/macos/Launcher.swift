import AppKit

private let files = FileManager.default
private let resources = Bundle.main.resourceURL!
private let smoke = CommandLine.arguments.contains("--check")
private let windowed = CommandLine.arguments.contains("--windowed") || (!smoke && NSEvent.modifierFlags.contains(.shift))
private let support = smoke ? files.temporaryDirectory.appendingPathComponent(UUID().uuidString)
    : files.urls(for: .applicationSupportDirectory, in: .userDomainMask)[0].appendingPathComponent("SyndWarsFX-KO")
private let game = support.appendingPathComponent("Game")
private let dataDirs = ["data", "qdata", "maps", "levels", "sound", "intro"]

private func activate() {
    NSApplication.shared.setActivationPolicy(.regular)
    NSApplication.shared.activate(ignoringOtherApps: true)
}

private func alert(_ title: String, _ detail: String) {
    activate()
    let box = NSAlert()
    box.messageText = title
    box.informativeText = detail
    box.addButton(withTitle: "확인")
    box.runModal()
}

private func hasData(_ folder: URL) -> Bool {
    dataDirs.allSatisfy { name in
        let dir = folder.appendingPathComponent(name)
        return (try? files.contentsOfDirectory(atPath: dir.path).isEmpty) == false
    }
}

private func selectData() -> URL? {
    activate()
    let panel = NSOpenPanel()
    panel.canChooseFiles = false
    panel.canChooseDirectories = true
    panel.prompt = "게임 데이터 가져오기"
    panel.message = "SyndWarsFX 설치 폴더를 선택하세요. 게임 데이터를 이 Mac에 복사합니다. 원본 파일은 변경하지 않습니다."
    while panel.runModal() == .OK, let source = panel.url {
        if hasData(source) { return source }
        alert("게임 데이터를 찾을 수 없습니다", "\(dataDirs.joined(separator: ", ")) 폴더가 모두 들어 있는 SyndWarsFX 설치 폴더를 선택하세요.")
    }
    return nil
}

private func prepare() throws {
    try files.createDirectory(at: support, withIntermediateDirectories: true)
    if !smoke && (!hasData(game) || NSEvent.modifierFlags.contains(.option)) {
        guard let source = selectData() else { exit(0) }
        let staging = support.appendingPathComponent(UUID().uuidString)
        try files.createDirectory(at: staging, withIntermediateDirectories: false)
        defer { try? files.removeItem(at: staging) }
        for name in dataDirs {
            try files.copyItem(at: source.appendingPathComponent(name), to: staging.appendingPathComponent(name))
        }
        if files.fileExists(atPath: game.path) {
            try files.moveItem(at: game, to: support.appendingPathComponent("Game-backup-\(UUID().uuidString)"))
        }
        try files.moveItem(at: staging, to: game)
    }
    try files.createDirectory(at: game, withIntermediateDirectories: true)
    let payload = resources.appendingPathComponent("Game")
    for item in try files.contentsOfDirectory(at: payload, includingPropertiesForKeys: nil) {
        let dest = game.appendingPathComponent(item.lastPathComponent)
        if item.lastPathComponent == "language" {
            // Keep the icon files installed separately from the text archives.
            for lang in try files.contentsOfDirectory(at: item, includingPropertiesForKeys: nil) {
                let target = dest.appendingPathComponent(lang.lastPathComponent)
                try files.createDirectory(at: target, withIntermediateDirectories: true)
                for file in try files.contentsOfDirectory(at: lang, includingPropertiesForKeys: nil) {
                    try Data(contentsOf: file).write(to: target.appendingPathComponent(file.lastPathComponent), options: .atomic)
                }
            }
            continue
        }
        if files.fileExists(atPath: dest.path) && item.lastPathComponent == "config.ini" { continue }
        let temp = support.appendingPathComponent(UUID().uuidString)
        try files.copyItem(at: item, to: temp)
        if files.fileExists(atPath: dest.path) {
            _ = try files.replaceItemAt(dest, withItemAt: temp)
        } else {
            try files.moveItem(at: temp, to: dest)
        }
    }
    if !smoke {
        let repair = Process()
        repair.executableURL = URL(fileURLWithPath: "/bin/bash")
        repair.arguments = [resources.appendingPathComponent("repair.sh").path, game.path,
                            support.appendingPathComponent("Packages").path]
        try repair.run()
        repair.waitUntilExit()
        if repair.terminationStatus != 0 {
            alert("게임 파일을 준비할 수 없습니다", "인터넷 연결과 저장 공간을 확인한 뒤 다시 실행하세요. SyndWarsFX의 그래픽, 음향, 레벨 파일이 필요합니다.")
            exit(1)
        }
    }
}

private func run(_ program: String, _ arguments: [String]) throws {
    let process = Process()
    let wine = resources.appendingPathComponent("Wine/bin/wine")
    process.executableURL = wine
    process.currentDirectoryURL = game
    process.arguments = [program] + arguments
    var env = ProcessInfo.processInfo.environment
    env["WINEPREFIX"] = support.appendingPathComponent("Prefix").path
    env["WINEDEBUG"] = "-all"
    env["MVK_CONFIG_LOG_LEVEL"] = "0"
    env["SDL_VIDEO_MINIMIZE_ON_FOCUS_LOSS"] = "0"
    env["SWFX_DESKTOP_FULLSCREEN"] = "1"
    env["SWFX_TRANSPARENT_CURSOR"] = "1"
    env["WINEDLLOVERRIDES"] = "mscoree,mshtml="
    env["PATH"] = wine.deletingLastPathComponent().path + ":/usr/bin:/bin:/usr/sbin:/sbin"
    process.environment = env
    if !smoke {
        let log = support.appendingPathComponent("launcher.log")
        files.createFile(atPath: log.path, contents: nil)
        let output = try FileHandle(forWritingTo: log)
        process.standardOutput = output
        process.standardError = output
    }
    if smoke {
        try process.run()
        process.waitUntilExit()
    } else {
        NSApplication.shared.setActivationPolicy(.accessory)
        process.terminationHandler = { _ in
            DispatchQueue.main.async {
                NSApplication.shared.stop(nil)
                if let event = NSEvent.otherEvent(with: .applicationDefined, location: .zero,
                    modifierFlags: [], timestamp: 0, windowNumber: 0, context: nil,
                    subtype: 0, data1: 0, data2: 0) {
                    NSApplication.shared.postEvent(event, atStart: true)
                }
            }
        }
        try process.run()
        NSApplication.shared.run()
    }
    if process.terminationStatus != 0 {
        if smoke { exit(process.terminationStatus) }
        alert("게임 실행 오류 (\(process.terminationStatus))", "Rosetta 설치와 게임 데이터를 확인하세요.\n로그 위치: \(support.path)")
        exit(1)
    }
}

do {
    defer { if smoke { try? files.removeItem(at: support) } }
    try prepare()
    if smoke {
        try prepare() // Check upgrades of an existing payload, too.
        try run("syndwarsfx.exe", ["--help"])
        try run("bflib_test_hangul.exe", [])
        let server = Process()
        server.executableURL = resources.appendingPathComponent("Wine/bin/wineserver")
        server.arguments = ["-w"]
        server.environment = ["WINEPREFIX": support.appendingPathComponent("Prefix").path]
        try server.run()
        server.waitUntilExit()
        print("Hangul test passed")
    } else {
        try run("syndwarsfx.exe", windowed ? ["-g", "-W"] : ["-g"])
    }
} catch {
    if smoke { print(error) }
    else { alert("SyndWarsFX를 실행할 수 없습니다", error.localizedDescription) }
    exit(1)
}
