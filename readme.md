# File Versioning System

This project is a custom **file versioning system** implemented in C++. It lets you create files, manage different versions, take snapshots, roll back to older versions, and query the most recent or most modified files.  

It uses a **custom HashMap implementation**, along with **Max Heaps** for efficiently tracking recent files and biggest version trees.

***

## Features
- Create new files (filenames cannot contain spaces).
- Read and modify file contents by insert or update operations.
- Take snapshots with optional descriptive messages.
- Roll back to previous versions or parent snapshots.
- Show detailed history of a file including version IDs and snapshot timestamps.
- Query:
  - **RECENT_FILES**: most recently accessed/modified files.
  - **BIGGEST_TREES**: files with the largest number of versions.

***

# Build Instructions
## For Mac or Linux:
### One time set up to run.
```bash
chmod +x compile.sh
```
### Run
```bash
./compile.sh
```
## For Windows:
### Run
```bash
.\compile.bat
```
***

## Commands

The program accepts interactive commands:

### File Operations
- **CREATE `<filename>`**  
  Create a new file. Example:  
  ```
  CREATE file1
  ```

- **READ `<filename>`**  
  Read current content.  
  ```
  READ file1
  ```

- **INSERT `<filename>` `<content>`**  
  Insert text into current version (or create a new version if snapshot).  
  ```
  INSERT file1 HelloWorld
  ```

- **UPDATE `<filename>` `<content>`**  
  Replace content (or create new version if snapshot).  
  ```
  UPDATE file1 NewContent
  ```

- **SNAPSHOT `<filename>` `<message>`**  
  Save current version as a permanent checkpoint.  
  ```
  SNAPSHOT file1 InitialCheck
  ```
- **ROLLBACK `<filename>` `<id>`**  
  Rollback to snapshot ID (leaving number space empty rollbacks to parent).  
  ```
  ROLLBACK file1 2
  ROLLBACK file1 
  ```

- **HISTORY `<filename>`**  
  Display snapshot history for a file.  
  ```
  HISTORY file1
  ```

### Query Operations
- **RECENT_FILES `<n>`**  
  Display top `n` most recently modified files.  
  ```
  RECENT_FILES 3
  ```

- **BIGGEST_TREES `<n>`**  
  Display top `n` files with the largest version trees.  
  ```
  BIGGEST_TREES 2
  ```

### Exit Program
- **QUIT / quit / Q / q**  
  Quit the program.

***

## Example Session

```text
CREATE file1
INSERT file1 Hello
SNAPSHOT file1 Initial
INSERT file1 World
HISTORY file1
RECENT_FILES 1
BIGGEST_TREES 1
QUIT
```
### Errors are Handled Cleanly When the user gives unkown commands.
***
