// cvs2-extract: the Japanese Dreamcast disc's files (Capcom vs. SNK 2: Millionaire Fighting 2001, T-1249M), taken
// from an image of the disc and written loose into a folder, as the PS Vita and Xbox 360 ports read them.
//
//   cvs2-extract [image] [output folder] [--no-pause]
//
// The image: a Redump BIN/CUE (the .cue), a GDI (the .gdi), or track 3 alone (its .bin, or an .iso of it). With no
// arguments it asks for them; an image dropped on the program works too. The output folder is by default "cvs2\disc"
// beside the image: copy that "cvs2" folder into ux0:data/ on the Vita, or its "disc" folder beside default.xex on the
// Xbox 360.
//
// The files are those of track 3, the GD-ROM's high-density area, which starts at sector 45000 and holds an
// ISO 9660 file system whose sectors count from the disc's start (as port/dc/dc_image.c reads it).
//
// Port by MDashK / AI assisted by Claude.

using System.Diagnostics;
using System.Text;

namespace CvS2Extract;

sealed class Track : IDisposable
{
    public const uint HdFirst = 45000;     // track 3's first sector
    public const int Sector = 2048;

    readonly FileStream file;
    readonly int size;                     // 2352 (raw, the data at 16) or 2048
    long at;                               // the file offset of track 3's first sector
    byte[] raw = Array.Empty<byte>();

    Track(FileStream file, int size)
    {
        this.file = file;
        this.size = size;
    }

    public string FileName => file.Name;

    // track 3 in path at offset, or 150 sectors (a pregap) either side of it
    public static Track? Open(string path, long offset, int size)
    {
        if (!File.Exists(path) || (size != 2352 && size != Sector))
        {
            return null;
        }
        var f = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.Read, 1 << 16);
        var t = new Track(f, size);
        foreach (int gap in new[] { 0, 150, -150 })
        {
            t.at = offset + (long)gap * size;
            if (t.at >= 0 && t.HasVolume())
            {
                return t;
            }
        }
        f.Dispose();
        return null;
    }

    bool HasVolume()
    {
        var s = new byte[Sector];
        return Read(HdFirst + 16, 1, s) && s[0] == 1 && Encoding.ASCII.GetString(s, 1, 5) == "CD001";
    }

    // n sectors from lba (the disc's numbering) into buf
    public bool Read(uint lba, int n, byte[] buf)
    {
        if (lba < HdFirst)
        {
            return false;
        }
        long pos = at + (long)(lba - HdFirst) * size;
        if (pos + (long)n * size > file.Length)
        {
            return false;
        }
        file.Position = pos;
        if (size == Sector)
        {
            return ReadAll(buf, n * Sector);
        }
        if (raw.Length < n * size)
        {
            raw = new byte[n * size];
        }
        if (!ReadAll(raw, n * size, raw))
        {
            return false;
        }
        for (int i = 0; i < n; i++)
        {
            Buffer.BlockCopy(raw, i * size + 16, buf, i * Sector, Sector);
        }
        return true;
    }

    bool ReadAll(byte[] buf, int bytes, byte[]? into = null)
    {
        var dst = into ?? buf;
        int done = 0;
        while (done < bytes)
        {
            int k = file.Read(dst, done, bytes - done);
            if (k <= 0)
            {
                return false;
            }
            done += k;
        }
        return true;
    }

    public void Dispose() => file.Dispose();
}

record Entry(string Name, uint Lba, uint Bytes);

static class Program
{
    // the Japanese disc (T-1249M, 1.001), told by its program's size and a few of its other files (port/dc/dc_gd.c)
    static readonly (string Name, long Size)[] DiscFiles =
    {
        ("1ST_READ.BIN", 2387249), ("FONT.BIN", 131104), ("SND_COMN.BIN", 712968), ("DM05TEX.BIN", 203200),
        ("ASK.BIN", 646064),
    };

    static bool pause = true;

    static int Main(string[] args)
    {
        Console.OutputEncoding = Encoding.UTF8;
        Console.WriteLine("Capcom vs. SNK 2 - disc extractor for the PS Vita and Xbox 360 ports");
        Console.WriteLine("Port by MDashK / AI assisted by Claude");
        Console.WriteLine();
        var rest = new List<string>();
        foreach (var a in args)
        {
            if (a == "--no-pause")
            {
                pause = false;
            }
            else if (a == "-h" || a == "--help" || a == "/?")
            {
                Usage();
                return 0;
            }
            else
            {
                rest.Add(a);
            }
        }
        if (Console.IsInputRedirected)
        {
            pause = false;
        }
        int code;
        try
        {
            code = Run(rest);
        }
        catch (Exception e)
        {
            Console.WriteLine();
            Console.WriteLine("Error: " + e.Message);
            code = 1;
        }
        if (pause)
        {
            Console.WriteLine();
            Console.Write("Press Enter to close.");
            Console.ReadLine();
        }
        return code;
    }

    static void Usage()
    {
        Console.WriteLine("cvs2-extract [image] [output folder] [--no-pause]");
        Console.WriteLine();
        Console.WriteLine("  image          the disc's .cue (Redump BIN/CUE), its .gdi, or track 3's .bin or .iso");
        Console.WriteLine("  output folder  where the files go; by default cvs2\\disc beside the image");
        Console.WriteLine();
        Console.WriteLine("Then, on the Vita: the cvs2 folder into ux0:data/ (ux0:data/cvs2/disc/1ST_READ.BIN ...);");
        Console.WriteLine("on the Xbox 360: the disc folder beside default.xex (CVS2\\disc\\1ST_READ.BIN ...).");
    }

    static string Unquote(string s) => s.Trim().Trim('"').Trim();

    static int Run(List<string> args)
    {
        string image;
        if (args.Count > 0)
        {
            image = Unquote(args[0]);
        }
        else
        {
            Console.WriteLine("Drag the disc's .cue (or .gdi) onto this window, then press Enter:");
            Console.Write("> ");
            image = Unquote(Console.ReadLine() ?? "");
        }
        if (image.Length == 0)
        {
            Usage();
            return 1;
        }
        image = Path.GetFullPath(image);
        if (Directory.Exists(image))
        {
            image = FindImage(image) ?? throw new Exception($"no .cue, .gdi, .bin or .iso in {image}");
        }
        if (!File.Exists(image))
        {
            throw new Exception($"{image} is not there");
        }
        string defaultOut = Path.Combine(Path.GetDirectoryName(image)!, "cvs2", "disc");
        string output;
        if (args.Count > 1)
        {
            output = Unquote(args[1]);
        }
        else if (args.Count == 0)
        {
            Console.WriteLine();
            Console.WriteLine($"Output folder (Enter for {defaultOut}):");
            Console.Write("> ");
            output = Unquote(Console.ReadLine() ?? "");
            if (output.Length == 0)
            {
                output = defaultOut;
            }
        }
        else
        {
            output = defaultOut;
        }
        output = Path.GetFullPath(output);

        Console.WriteLine();
        Console.WriteLine($"Image:  {image}");
        using var track = OpenImage(image) ??
                          throw new Exception("no ISO 9660 track 3 found in the image (is it the Dreamcast disc, a GD-ROM dump?)");
        Console.WriteLine($"Track 3: {Path.GetFileName(track.FileName)}");

        var entries = ReadFileSystem(track);
        foreach (var (name, size) in DiscFiles)
        {
            var e = entries.Find(x => x.Name.Equals(name, StringComparison.OrdinalIgnoreCase));
            if (e == null || e.Bytes != size)
            {
                throw new Exception($"this is not the Japanese Dreamcast disc (T-1249M): {name} is " +
                                    (e == null ? "missing" : $"{e.Bytes} bytes, not {size}"));
            }
        }
        long total = entries.Sum(e => (long)e.Bytes);
        Console.WriteLine($"Files:  {entries.Count}, {total / (1024.0 * 1024.0):F0} MB");
        Console.WriteLine($"Output: {output}");
        Console.WriteLine();

        Extract(track, entries, output, total);

        foreach (var (name, size) in DiscFiles)
        {
            var f = new FileInfo(Path.Combine(output, name));
            if (!f.Exists || f.Length != size)
            {
                throw new Exception($"{f.FullName} did not come out right");
            }
        }
        Console.WriteLine();
        Console.WriteLine("Done. The disc's files are in:");
        Console.WriteLine("  " + output);
        Console.WriteLine();
        Console.WriteLine("PS Vita: copy them so that the game finds ux0:data/cvs2/disc/1ST_READ.BIN");
        if (Path.GetFileName(output).Equals("disc", StringComparison.OrdinalIgnoreCase) &&
            Path.GetFileName(Path.GetDirectoryName(output) ?? "").Equals("cvs2", StringComparison.OrdinalIgnoreCase))
        {
            Console.WriteLine("  (copy the whole \"cvs2\" folder into ux0:data/, e.g. with VitaShell's USB or FTP).");
        }
        Console.WriteLine("Xbox 360: copy the \"disc\" folder into the game's folder, beside default.xex.");
        return 0;
    }

    static string? FindImage(string dir)
    {
        foreach (var pattern in new[] { "*.cue", "*.gdi", "*(Track 3).bin", "track03.bin", "*.iso" })
        {
            var found = Directory.GetFiles(dir, pattern);
            if (found.Length > 0)
            {
                return found[0];
            }
        }
        return null;
    }

    static Track? OpenImage(string image)
    {
        string ext = Path.GetExtension(image).ToLowerInvariant();
        string dir = Path.GetDirectoryName(image)!;
        switch (ext)
        {
        case ".cue":
            return CueTrack(dir, image);
        case ".gdi":
            return GdiTrack(dir, image);
        case ".iso":
            return Track.Open(image, 0, new FileInfo(image).Length % 2352 == 0 &&
                                        new FileInfo(image).Length % 2048 != 0 ? 2352 : Track.Sector);
        default:
            return Track.Open(image, 0, 2352) ?? Track.Open(image, 0, Track.Sector);
        }
    }

    // the fields of a .cue or .gdi line: words, or quoted names
    static List<string> Fields(string line)
    {
        var list = new List<string>();
        int i = 0;
        while (i < line.Length)
        {
            if (char.IsWhiteSpace(line[i]))
            {
                i++;
                continue;
            }
            if (line[i] == '"')
            {
                int end = line.IndexOf('"', i + 1);
                end = end < 0 ? line.Length : end;
                list.Add(line.Substring(i + 1, end - i - 1));
                i = end + 1;
            }
            else
            {
                int start = i;
                while (i < line.Length && !char.IsWhiteSpace(line[i]))
                {
                    i++;
                }
                list.Add(line.Substring(start, i - start));
            }
        }
        return list;
    }

    // track 3 as a .cue names it: its FILE, and INDEX 01's place in it
    static Track? CueTrack(string dir, string sheet)
    {
        string file = "";
        int track = 0, size = 2352;
        foreach (var line in File.ReadLines(sheet))
        {
            var f = Fields(line);
            if (f.Count < 2)
            {
                continue;
            }
            switch (f[0].ToUpperInvariant())
            {
            case "FILE":
                file = f[1];
                break;
            case "TRACK":
                track = int.TryParse(f[1], out int n) ? n : 0;
                size = f.Count > 2 && f[2].Contains("2048") ? Track.Sector : 2352;
                break;
            case "INDEX":
                if (track == 3 && f.Count > 2 && f[1] == "01")
                {
                    var msf = f[2].Split(':');
                    int frames = msf.Length == 3 ? (int.Parse(msf[0]) * 60 + int.Parse(msf[1])) * 75 + int.Parse(msf[2]) : 0;
                    return Track.Open(Path.Combine(dir, file), (long)frames * size, size);
                }
                break;
            }
        }
        return null;
    }

    // track 3 as a .gdi names it: "3 45000 4 2352 track03.bin 0"
    static Track? GdiTrack(string dir, string sheet)
    {
        foreach (var line in File.ReadLines(sheet).Skip(1))
        {
            var f = Fields(line);
            if (f.Count >= 5 && f[0] == "3" && int.TryParse(f[3], out int size))
            {
                return Track.Open(Path.Combine(dir, f[4]), 0, size);
            }
        }
        return null;
    }

    static List<Entry> ReadFileSystem(Track t)
    {
        var vol = new byte[Track.Sector];
        if (!t.Read(Track.HdFirst + 16, 1, vol))
        {
            throw new Exception("the image's volume could not be read");
        }
        var entries = new List<Entry>();
        Walk(t, BitConverter.ToUInt32(vol, 158), BitConverter.ToUInt32(vol, 166), "", 0, entries);
        if (entries.Count == 0)
        {
            throw new Exception("the image's file system could not be read");
        }
        return entries;
    }

    // a folder's files and those below it
    static void Walk(Track t, uint lba, uint bytes, string path, int depth, List<Entry> entries)
    {
        int n = (int)((bytes + Track.Sector - 1) / Track.Sector);
        if (depth > 8 || n == 0 || n > 4096)
        {
            throw new Exception("the image's file system is not as expected");
        }
        var d = new byte[n * Track.Sector];
        if (!t.Read(lba, n, d))
        {
            throw new Exception("a folder of the image could not be read");
        }
        int i = 0;
        while (i + 33 < d.Length)
        {
            int len = d[i], nameLen = d[i + 32];
            if (len == 0)
            {
                i = (i / Track.Sector + 1) * Track.Sector;     // records do not cross sectors
                continue;
            }
            if (len < 34 || i + len > d.Length || nameLen == 0 || 33 + nameLen > len)
            {
                break;
            }
            uint at = BitConverter.ToUInt32(d, i + 2), size = BitConverter.ToUInt32(d, i + 10);
            bool folder = (d[i + 25] & 2) != 0;
            if (!(nameLen == 1 && (d[i + 33] == 0 || d[i + 33] == 1)))     // not the folder itself or its parent
            {
                string name = Encoding.ASCII.GetString(d, i + 33, nameLen);
                int semi = name.IndexOf(';');
                name = semi >= 0 ? name.Substring(0, semi) : name;
                if (name.Length == 0 || name.Contains('/') || name.Contains('\\') || name == ".." || name.Contains(':'))
                {
                    throw new Exception($"a file of the image has a name that can't be written: {name}");
                }
                string full = path.Length > 0 ? path + "/" + name : name;
                if (folder)
                {
                    Walk(t, at, size, full, depth + 1, entries);
                }
                else
                {
                    entries.Add(new Entry(full, at, size));
                }
            }
            i += len;
        }
    }

    static void Extract(Track t, List<Entry> entries, string output, long total)
    {
        const int Chunk = 256;     // sectors a read
        // in the disc's order, 1ST_READ.BIN last: until it is there, the folder is not taken for a whole disc
        var order = entries.OrderBy(e => e.Name.Equals("1ST_READ.BIN", StringComparison.OrdinalIgnoreCase) ? 1 : 0)
                           .ThenBy(e => e.Lba).ToList();
        Directory.CreateDirectory(output);
        var first = new FileInfo(Path.Combine(output, "1ST_READ.BIN"));
        if (first.Exists)
        {
            first.Delete();     // a run that stops leaves no folder that looks whole
        }
        var buf = new byte[Chunk * Track.Sector];
        long done = 0;
        int lastPct = -1;
        var clock = Stopwatch.StartNew();
        foreach (var e in order)
        {
            string path = Path.Combine(output, e.Name.Replace('/', Path.DirectorySeparatorChar));
            Directory.CreateDirectory(Path.GetDirectoryName(path)!);
            using (var w = new FileStream(path, FileMode.Create, FileAccess.Write, FileShare.None, 1 << 16))
            {
                uint lba = e.Lba;
                long left = e.Bytes;
                while (left > 0)
                {
                    int k = (int)Math.Min(Chunk, (left + Track.Sector - 1) / Track.Sector);
                    int bytes = (int)Math.Min((long)k * Track.Sector, left);
                    if (!t.Read(lba, k, buf))
                    {
                        throw new Exception($"the image could not be read at {e.Name}");
                    }
                    w.Write(buf, 0, bytes);
                    lba += (uint)k;
                    left -= bytes;
                    done += bytes;
                    int pct = total > 0 ? (int)(done * 100 / total) : 100;
                    if (pct != lastPct)
                    {
                        lastPct = pct;
                        int bar = pct / 4;
                        Console.Write($"\r[{new string('#', bar)}{new string('.', 25 - bar)}] {pct,3}%  {done >> 20} of {total >> 20} MB ");
                    }
                }
            }
        }
        Console.WriteLine();
        Console.WriteLine($"{entries.Count} files written in {clock.Elapsed.TotalSeconds:F1} s.");
    }
}
