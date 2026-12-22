# KpOS Command Reference

Commands are typed at the prompt and run when you press Enter. Type `help` to see the list, or `help 2`, `help 3`, and so on for more pages.

Arguments are separated by spaces. Extra spaces are ignored. Commands are case-sensitive, so type them in lowercase.

Short names (like `prt`) run the same command as the long name (like `prompt`). Both work.

---

## General

### `help [page]`
Shows the command list as a table, 12 commands per page.
```
> help 2
```

### `version`
Shows the KpOS version.

### `about`
Shows the KpOS banner and version.

### `clear`
Clears the screen. New text uses the current text color.

### `echo <text>`
Prints the text that follows, with single spaces between words.
```
> echo hello   world
hello world
```

### `history [clear]`
With no argument, lists the commands you've run in this session (up to the last 16). `history clear` empties the list.

Use the Up and Down arrows to recall earlier commands at the prompt.

---

## Text color

### `color <0-15>`
Changes the color of normal text. The background stays black. See `color-dock.md` for the color numbers.
```
> color 10
Color changed.
```

---

## System information

### `status`
Shows four lines in one view:
- **Uptime:** minutes and seconds since boot
- **Memory:** free memory in MB and in 4 KB pages
- **Heap:** free bytes in the kernel heap
- **Disk:** total sectors, and whether the disk has a KPFS file system

### `meminfo`
Shows free physical memory in pages and KB, and free heap memory in bytes.

### `uptime`
Shows the seconds since boot. This is approximate, based on the system timer.

### `cpuinfo`
Shows the CPU vendor name, such as `GenuineIntel` or `AuthenticAMD`.

### `date`
Shows the clock time from the computer's clock chip, as `YYYY-MM-DD HH:MM:SS`. Some firmware stores this in UTC, so the time may be off by a few hours.

---

## Keyboard

### `keymap [us | de]`
With no argument, shows the current layout. With `us` or `de`, switches to that layout.

- **us:** the standard US layout. This is the default after every boot.
- **de:** the German (QWERTZ) layout. Y and Z swap places, and ä, ö, ü, and ß are typed with the keys in their German positions.

The layout resets to US after a reboot. Characters on AltGr (such as @, €, {, and [ on a German keyboard) are not supported yet.

---

## Files and folders

### `ls`
Lists the files and folders in the current folder. Files show their size in bytes, and folders end with `/`.

### `mkdir <name>`
Creates a folder in the current folder.

### `cd <name>`
Changes into a folder. Use `cd ..` to go up, `cd /` to go to the root, and `cd` with no name to go to the root.

### `pwd`
Shows the path of the current folder.

### `write <name> <text>`
Creates a file with the text that follows the name, or replaces the file if it already exists. The text is limited to one shell line (127 characters). For longer files, use `edit`.

### `cat <name>`
Shows the contents of a file.

### `edit <name>`
Opens a full-screen text editor for a file. If the file doesn't exist, the editor starts empty, and the file is created on the first save.

- Type to add text. Enter starts a new line, and Backspace deletes the last character.
- Ctrl+S saves. The footer shows whether the save worked.
- Ctrl+Q leaves the editor. If there are unsaved changes, press it twice to discard them.

Limits: files can be up to 2048 bytes. Text is added at the end, and arrow keys don't move the cursor yet.

### `rm <name>`
Deletes a file, or an empty folder.

### `rm -y <folder>`
Deletes a folder and everything inside it. Without `-y`, a folder that still has items is protected, and the command tells you to use `-y`. You can't delete a folder you're inside, or any folder above you in the path.

### `mv <name> <folder>`
Moves a file or folder into another folder. The folder can be `..` (up one level), `/` (the root), or the name of a folder in the current folder. Moving a folder into itself or one of its subfolders is refused.

### `rename <old> <new>`
Renames a file or folder in the current folder.

### `find <text>`
Searches the whole disk, starting from the root, for names that contain the text. Matching is case-sensitive. Each match is printed with its full path, and folders end with `/`.
```
> find notes
/docs/notes.txt
/archive/old-notes.txt
2 matches
```

### `tree`
Shows the current folder and everything inside it, as an indented tree with file sizes. It stops at 8 levels deep.

### `wc <name>`
Counts the lines, words, and bytes in a file. A line ends at each Enter. Words are groups of text separated by spaces or line breaks.
```
> wc notes.txt
3 lines, 14 words, 87 bytes
```

### `cp <name> <new name>`
Copies a file in the current folder. The copy needs a new name, and `cp` refuses if the name is taken.

### `cp -r <folder> <new name>`
Copies a folder and everything inside it, including subfolders, into the current folder under the new name. If the copy runs out of space, the partial copy is removed and the original is left as it was.

### `hexdump <name>`
Shows a file as raw bytes, in rows of 16. Each row has an offset, the hex values, and a text column. Non-printable bytes show as dots.
```
> hexdump hello.txt
0000  68 65 6C 6C 6F 20 4B 70 4F 53 00 00 00 00 00 00 |hello KpOS......|
```

---

## Disk

### `disks`
Checks for the primary disk. Shows its size in sectors and MB, and whether it has a KPFS file system.

### `format yes`
Erases the whole disk and sets up KPFS. Everything on the disk is lost. Typing `format` without `yes` shows a warning and does nothing.

---

## Sleep and power

### `sleep`
Turns the screen to black with an animated KpOS title and progress bar. Press Space to wake it, and the screen comes back exactly as it was.

### `sleep <1-60>`
Does the same for the given number of seconds. The footer counts down, and Space wakes it early.

### `suspend`
The same screen as `sleep`, with a "Suspended" label. Your session, including the command history and the current line, is kept in memory and restored when you press Space. This does not survive a power cut.

### `reboot`
Restarts the machine. Ctrl+Alt+Delete does the same thing.

### `shutdown`
Powers off the machine using ACPI. Works in QEMU and should work on machines with ACPI support. If it fails, KpOS shows an error, and the window can be closed manually.

---

## Fun

### `beep`
Plays a short tone through the PC speaker. Some machines may have the speaker disabled.

### `fortune`
Prints a random quote.

### `roll`
Rolls a six-sided die.

---

## Prompt and input

### `prompt <text>` (or `prt`)
Changes the text at the start of the prompt. `prt reset` restores `>`.
```
> prt kpos
kpos >
```

### `promptcolor <0-15>` (or `prc`)
Changes the color of the prompt.

### `inputcolor <0-15>` (or `pic`)
Changes the color of characters you type.

### `pef <text> | clock | reaction | check | reset`
Changes what appears between the prompt and what you type.

- `pef <text>` prints your own text, up to 15 characters.
- `pef clock` shows the time when the prompt was drawn, such as `[14:32:05]`. It updates after every Enter.
- `pef reaction` puts `:)` at the right edge of the line you typed if the command worked, or `:(` if it failed.
- `pef check` puts a check mark at the right edge if the command worked, or `X` if it failed.
- `pef reset` restores the default space.

A command counts as failed if it prints a warning, an error, or a usage hint.

---

## Keyboard shortcuts

| Key | Action |
|-----|--------|
| Up / Down | Move through command history |
| Left / Right | Move the cursor within the line |
| Home / End | Jump to the start or end of the line |
| Backspace | Delete the character before the cursor |
| Delete | Delete the character under the cursor |
| Ctrl+C | Cancel the current line |
| Ctrl+L | Clear the screen and keep the line you're typing |
| Ctrl+Alt+Del | Reboot |

In QEMU, Ctrl+Alt+Delete may release the mouse instead. Use **View > Send Key > Ctrl+Alt+Delete** from the QEMU menu.

---

## Hidden

Hidden commands don't appear in `help`, but they still work if typed.

### `halt`
Stops the CPU. The keyboard stops responding until you close the window. Use `shutdown` to turn the machine off.