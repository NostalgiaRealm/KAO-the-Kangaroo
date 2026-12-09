/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 1000141c FUN_1000141c
 * Signature and identifiers may be inferred. Body: 1000141c-1000146d
 * Decompiler message: 
 */

int __cdecl FUN_1000141c(undefined1 *param_1,byte *param_2)

{
  int iVar1;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_1c = param_1;
  local_24 = param_1;
  local_18 = 0x42;
  local_20 = 0x7fffffff;
  iVar1 = FUN_100017bb((int *)&local_24,param_2,(undefined4 *)&stack0x0000000c);
  local_20 = local_20 + -1;
  if (local_20 < 0) {
    FUN_100016a3(0,(int *)&local_24);
  }
  else {
    *local_24 = 0;
  }
  return iVar1;
}

