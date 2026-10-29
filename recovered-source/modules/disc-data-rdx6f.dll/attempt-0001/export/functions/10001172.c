/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001172 thunk_FUN_10005690
 * Signature and identifiers may be inferred. Body: 10001172-10001176
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10005690(undefined4 param_1)

{
  int iVar1;
  
  if (*(int *)(&DAT_10028dd4 + DAT_10025cbc * 0x2fc4) != 0) {
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x29,param_1);
    return;
  }
  iVar1 = 8;
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x18,8);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x19,(-(uint)(iVar1 != 0) & 0xfffffffc) + 8);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0xf,iVar1);
  return;
}

