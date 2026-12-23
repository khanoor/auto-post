#!/bin/bash
# Render on-screen text to alpha masks with macOS CoreText (no extra libraries).
#   ./out15/render --texts | ./tools/textmask.sh out15/text.bin
# stdin lines: font|px|text  (font 0 = Avenir Next Condensed Heavy, 1 = ... DemiBold)
# out: per line int32 w, int32 h, then w*h bytes of coverage (top row first), tight to the glyphs + 4 px pad.
set -euo pipefail
SW="$(mktemp -d)/textmask.swift"
cat > "$SW" <<'SWIFT'
import Foundation
import CoreText
import CoreGraphics
let names = ["AvenirNextCondensed-Heavy", "AvenirNextCondensed-DemiBold"]
var out = Data()
func le(_ v: Int) { var x = Int32(v).littleEndian; withUnsafeBytes(of: &x) { out.append(contentsOf: $0) } }
let gray = CGColorSpaceCreateDeviceGray()
let probe = CGContext(data: nil, width: 4, height: 4, bitsPerComponent: 8, bytesPerRow: 4, space: gray, bitmapInfo: CGImageAlphaInfo.none.rawValue)!
var n = 0
while let line = readLine() {
    let p = line.split(separator: "|", maxSplits: 2, omittingEmptySubsequences: false)
    if p.count < 3 { continue }
    let fi = Int(p[0]) ?? 0, px = CGFloat(Double(p[1]) ?? 40)
    let font = CTFontCreateWithName(names[fi] as CFString, px, nil)
    if n == 0 || fi != 0 { FileHandle.standardError.write("font: \(CTFontCopyPostScriptName(font))\n".data(using: .utf8)!) }
    let attrs: [NSAttributedString.Key: Any] = [
        NSAttributedString.Key(kCTFontAttributeName as String): font,
        NSAttributedString.Key(kCTKernAttributeName as String): px * 0.02,
        NSAttributedString.Key(kCTForegroundColorAttributeName as String): CGColor(gray: 1, alpha: 1)]
    let ln = CTLineCreateWithAttributedString(NSAttributedString(string: String(p[2]), attributes: attrs))
    let b = CTLineGetImageBounds(ln, probe), pad = 4
    let w = Int(ceil(b.width)) + 2 * pad, h = Int(ceil(b.height)) + 2 * pad
    let ctx = CGContext(data: nil, width: w, height: h, bitsPerComponent: 8, bytesPerRow: 0, space: gray, bitmapInfo: CGImageAlphaInfo.none.rawValue)!
    ctx.setFillColor(gray: 0, alpha: 1); ctx.fill(CGRect(x: 0, y: 0, width: w, height: h))
    ctx.setShouldAntialias(true)
    ctx.textPosition = CGPoint(x: CGFloat(pad) - b.origin.x, y: CGFloat(pad) - b.origin.y)
    CTLineDraw(ln, ctx)
    le(w); le(h)
    let base = ctx.data!.assumingMemoryBound(to: UInt8.self)
    for y in 0..<h { out.append(base + y * ctx.bytesPerRow, count: w) }
    n += 1
}
try! out.write(to: URL(fileURLWithPath: CommandLine.arguments[1]))
FileHandle.standardError.write("\(n) text masks\n".data(using: .utf8)!)
SWIFT
swift "$SW" "$1"
