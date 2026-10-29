/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10006830 FUN_10006830
 * Signature and identifiers may be inferred. Body: 10006830-100068fd
 * Decompiler message: 
 */

void FUN_10006830(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  if (DAT_10025d10 == 0) {
    iVar2 = (**(code **)(*DAT_100bed34 + 0x68))(DAT_100bed34);
    if (iVar2 == -0x7789ff1f) {
      iVar2 = (**(code **)(*DAT_100bed34 + 0x50))
                        (DAT_100bed34,*(undefined4 *)(DAT_100de130 + 4),0x811);
      if (iVar2 != 0) {
        puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
        pcVar3 = thunk_FUN_10003470(iVar2);
        (*(code *)*puVar1)(s_rdx6__IDirectDraw4__SetCooperati_1001e7a4,pcVar3);
      }
      iVar2 = (**(code **)(*DAT_100bed34 + 0x54))
                        (DAT_100bed34,DAT_10025cc0,DAT_10025cc8,DAT_10025ccc,0,0);
      if (iVar2 != 0) {
        puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
        pcVar3 = thunk_FUN_10003470(iVar2);
        (*(code *)*puVar1)(s_rdx6__IDirectDraw4__SetDisplayMo_1001e768,pcVar3);
      }
      iVar2 = (**(code **)(*DAT_100bed34 + 100))(DAT_100bed34);
      if (iVar2 != 0) {
        puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
        pcVar3 = thunk_FUN_10003470(iVar2);
        (*(code *)*puVar1)(s_rdx6__IDirectDraw4__RestoreAllSu_1001e728,pcVar3);
      }
      thunk_FUN_100067e0();
    }
  }
  return;
}

