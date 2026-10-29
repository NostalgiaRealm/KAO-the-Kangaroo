/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100046a0 FUN_100046a0
 * Signature and identifiers may be inferred. Body: 100046a0-1000470b
 * Decompiler message: 
 */

void __cdecl
FUN_100046a0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,int *param_4,
            undefined4 *param_5,undefined4 *param_6,int param_7,int param_8)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_7 * 0x50 + param_8 * 0x2fc4;
  *param_1 = *(undefined4 *)(&DAT_10025ecc + iVar1);
  *param_2 = *(undefined4 *)(&DAT_10025ed4 + iVar1);
  *param_3 = *(undefined4 *)(&DAT_10025ed8 + iVar1);
  *param_5 = *(undefined4 *)(&DAT_10025f14 + iVar1);
  iVar2 = thunk_FUN_10003390(param_8);
  *param_4 = iVar2;
  *param_6 = *(undefined4 *)(&DAT_10025f18 + iVar1);
  return;
}

