Option Explicit

Dim shell, fso, runtimeDir, gameDir, gameExe, env
Set shell = CreateObject("WScript.Shell")
Set fso = CreateObject("Scripting.FileSystemObject")

runtimeDir = fso.GetParentFolderName(WScript.ScriptFullName)
gameDir = fso.GetParentFolderName(runtimeDir)
shell.CurrentDirectory = gameDir

Set env = shell.Environment("Process")
env("PATH") = runtimeDir & ";" & env("PATH")

gameExe = fso.BuildPath(gameDir, "GeometryDash.exe")
shell.Run """" & gameExe & """", 1, False
