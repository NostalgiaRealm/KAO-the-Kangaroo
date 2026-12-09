/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001172 thunk_FUN_10005680
 * Signature and identifiers may be inferred. Body: 10001172-10001176
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10005680(undefined4 param_1)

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

