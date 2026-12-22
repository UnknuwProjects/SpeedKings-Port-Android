package com.unknuw.speedkings.unofficial;

import java.io.File;
import java.io.RandomAccessFile;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.util.ArrayDeque;
import java.util.HashSet;
import java.util.Locale;
import java.util.Set;

// The launcher's ISO check, as strict as the native side (game_files.cpp):
// an Xbox disc image (xiso, or a full dump with the game partition past the
// video one) whose root default.xbe hashes to the exact USA release this
// build was recompiled from. Issue #1 was an ISO that passed the old
// magic-only check, then booted to a black screen because the native side
// rejected its xbe as another release; now the launcher says so up front
// and MAIN stays off. Pure java.io, so the check is host-testable.
final class IsoValidator {

    enum Result {
        OK,            // the supported USA disc
        NOT_XBOX,      // no XDVDFS volume descriptor at either partition
        NO_XBE,        // Xbox image, but no default.xbe in the root
        WRONG_RELEASE, // default.xbe present, SHA-1 is another release
        CORRUPT        // tables or the xbe run past the end of the file
    }

    // SHA-1 of the USA default.xbe this build was recompiled from; the
    // native side checks the same value (kImageSha1, written by CMake).
    static final String EXPECTED_XBE_SHA1 =
            "dcb86b02c4b6b4b9e8c20159132fb547ecb8b28a";

    private static final byte[] MAGIC =
            "MICROSOFT*XBOX*MEDIA".getBytes(StandardCharsets.US_ASCII);
    private static final long[] PARTITIONS = {0, 0x18300000L};
    private static final int SECTOR = 2048;
    private static final int VOLUME = 32 * SECTOR; // sector 32 of the partition
    private static final int ENTRY_HEAD = 0xE;
    private static final int FOLDER = 0x10;
    private static final long MAX_TABLE = 16L << 20;

    private IsoValidator() {}

    static Result validate(File f) {
        return validate(f, EXPECTED_XBE_SHA1);
    }

    static Result validate(File f, String expectedSha1) {
        if (f == null || !f.isFile() || f.length() <= 0) return Result.NOT_XBOX;
        try (RandomAccessFile raf = new RandomAccessFile(f, "r")) {
            long len = raf.length();
            boolean sawXbox = false;
            for (long base : PARTITIONS) {
                long volume = base + VOLUME;
                if (len < volume + SECTOR) continue;
                byte[] vol = new byte[SECTOR];
                raf.seek(volume);
                raf.readFully(vol);
                if (!magicAt(vol, 0) || !magicAt(vol, 0x7EC))
                    continue;
                sawXbox = true;
                long rootSector = u32(vol, 0x14);
                long rootSize = u32(vol, 0x18);
                Result r = checkRoot(raf, len, base, rootSector, rootSize,
                                     expectedSha1);
                // a partition that parses decides; a corrupt one may just
                // be the video partition of a full dump, so keep looking
                if (r != Result.CORRUPT) return r;
                if (base == PARTITIONS[PARTITIONS.length - 1]) return r;
            }
            return sawXbox ? Result.CORRUPT : Result.NOT_XBOX;
        } catch (Exception e) {
            return Result.CORRUPT;
        }
    }

    // Walk the root folder's entry tree (left/right offsets in 4-byte
    // units, 0 for none; +4 sector, +8 size, +0xC attributes, +0xD name
    // length, +0xE name) looking for default.xbe, then hash it.
    private static Result checkRoot(RandomAccessFile raf, long len, long base,
                                    long rootSector, long rootSize,
                                    String expectedSha1) throws Exception {
        if (rootSize == 0) return Result.NO_XBE;
        if (rootSize > MAX_TABLE) return Result.CORRUPT;
        long tableAt = base + rootSector * SECTOR;
        if (tableAt < 0 || tableAt + rootSize > len) return Result.CORRUPT;
        byte[] table = new byte[(int) rootSize];
        raf.seek(tableAt);
        raf.readFully(table);

        ArrayDeque<Integer> todo = new ArrayDeque<>();
        Set<Integer> seen = new HashSet<>();
        todo.push(0);
        while (!todo.isEmpty()) {
            int at = todo.pop();
            if (at < 0 || at + ENTRY_HEAD > rootSize || !seen.add(at / 4))
                continue;
            int left = u16(table, at);
            int right = u16(table, at + 2);
            if (left == 0xFFFF) continue; // empty table marker
            long sector = u32(table, at + 4);
            long size = u32(table, at + 8);
            int attributes = table[at + 0xC] & 0xFF;
            int nameLen = table[at + 0xD] & 0xFF;
            if (at + ENTRY_HEAD + nameLen > rootSize) continue;
            if (left != 0) todo.push(left * 4);
            if (right != 0) todo.push(right * 4);
            String name = new String(table, at + ENTRY_HEAD, nameLen,
                                     StandardCharsets.US_ASCII);
            if ((attributes & FOLDER) != 0
                    || !name.equalsIgnoreCase("default.xbe"))
                continue;
            long xbeAt = base + sector * SECTOR;
            if (size == 0 || xbeAt < 0 || xbeAt + size > len)
                return Result.CORRUPT;
            return sha1(raf, xbeAt, size).equals(expectedSha1)
                    ? Result.OK : Result.WRONG_RELEASE;
        }
        return Result.NO_XBE;
    }

    private static String sha1(RandomAccessFile raf, long at, long size)
            throws Exception {
        MessageDigest digest = MessageDigest.getInstance("SHA-1");
        byte[] buf = new byte[1 << 16];
        raf.seek(at);
        long left = size;
        while (left > 0) {
            int n = raf.read(buf, 0, (int) Math.min(buf.length, left));
            if (n <= 0) throw new java.io.EOFException("short xbe");
            digest.update(buf, 0, n);
            left -= n;
        }
        StringBuilder hex = new StringBuilder(40);
        for (byte b : digest.digest())
            hex.append(String.format(Locale.US, "%02x", b));
        return hex.toString();
    }

    private static boolean magicAt(byte[] vol, int at) {
        for (int i = 0; i < MAGIC.length; i++)
            if (vol[at + i] != MAGIC[i]) return false;
        return true;
    }

    private static int u16(byte[] b, int at) {
        return (b[at] & 0xFF) | ((b[at + 1] & 0xFF) << 8);
    }

    private static long u32(byte[] b, int at) {
        return (b[at] & 0xFFL) | ((b[at + 1] & 0xFFL) << 8)
                | ((b[at + 2] & 0xFFL) << 16) | ((b[at + 3] & 0xFFL) << 24);
    }
}
