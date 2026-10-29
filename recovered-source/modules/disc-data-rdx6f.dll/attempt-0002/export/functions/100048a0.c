/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100048a0 thunk_FUN_10004eb0
 * Signature and identifiers may be inferred. Body: 100048a0-100048a4
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_10004eb0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  _DAT_10022cac = 0;
  _DAT_10022ca8 = 0;
  iVar2 = (**(code **)(*DAT_100bed48 + 0x24))(DAT_100bed48);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(s_d3d_BeginScene_error___s_1001e4d0,pcVar3);
  }
  return;
}

