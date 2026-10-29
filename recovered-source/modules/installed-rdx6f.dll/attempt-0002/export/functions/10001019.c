/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001019 thunk_FUN_100014e0
 * Signature and identifiers may be inferred. Body: 10001019-1000101d
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl thunk_FUN_100014e0(int param_1)

{
  int iVar1;
  
  DAT_10025cbc = param_1;
  DAT_10025d1c = thunk_FUN_10003390(param_1);
  DAT_10025d20 = 1;
  iVar1 = param_1 * 0x2fc4;
  _DAT_10025e14 = *(undefined4 *)(&DAT_10028dd0 + iVar1);
  DAT_10025d24 = *(undefined4 *)(&DAT_10028db0 + iVar1);
  _DAT_10025ca8 = *(undefined4 *)(&DAT_10025e30 + iVar1);
  _DAT_10025cac = *(undefined4 *)(&DAT_10025e34 + iVar1);
  _DAT_10025cb0 = *(undefined4 *)(&DAT_10025e38 + iVar1);
  DAT_10025e0c = *(undefined4 *)(&DAT_10028dc8 + iVar1);
  _DAT_10025cb4 = *(undefined4 *)(&DAT_10025e3c + iVar1);
  return;
}

