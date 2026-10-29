/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100068a0 FUN_100068a0
 * Signature and identifiers may be inferred. Body: 100068a0-1000696d
 * Decompiler message: 
 */

void FUN_100068a0(void)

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
      thunk_FUN_10006850();
    }
  }
  return;
}

