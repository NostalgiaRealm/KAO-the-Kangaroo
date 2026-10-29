/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100010a0 thunk_FUN_10001bb0
 * Signature and identifiers may be inferred. Body: 100010a0-100010a4
 * Decompiler message: 
 */

void thunk_FUN_10001bb0(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined1 auStack_68 [4];
  undefined4 auStack_64 [20];
  undefined4 uStack_14;
  
  if (DAT_100bed54 != 0) {
    puVar3 = auStack_64;
    for (iVar2 = 0x19; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    uStack_14 = 0;
    auStack_64[0] = 100;
    iVar2 = (**(code **)(*DAT_100bed44 + 0x60))(DAT_100bed44);
    if (iVar2 == -0x7789fe3e) {
      (**(code **)(*DAT_100bed44 + 0x6c))(DAT_100bed44);
    }
    if ((300 < DAT_10025cc0) &&
       (iVar2 = (**(code **)(*DAT_100bed44 + 0x14))
                          (DAT_100bed44,&stack0xffffff88,0,0,0x3000000,auStack_68), iVar2 != 0)) {
      puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar1 = thunk_FUN_10003470(iVar2);
      (*(code *)*puVar3)(s_ZBuffer_Clear_failed___s__1001cad0,pcVar1);
    }
    if (DAT_10025d10 == 0) {
      iVar2 = (**(code **)(*DAT_100bed3c + 0x60))(DAT_100bed3c);
      if (iVar2 == -0x7789fe3e) {
        (**(code **)(*DAT_100bed3c + 0x6c))(DAT_100bed3c);
      }
      iVar2 = (**(code **)(*DAT_100bed3c + 0x2c))(DAT_100bed3c,0,8);
      while (iVar2 == -0x7789fde4) {
        iVar2 = (**(code **)(*DAT_100bed3c + 0x2c))(DAT_100bed3c,0,8);
      }
    }
    else if ((300 < DAT_10025ca0 - DAT_10025c98) &&
            (iVar2 = (**(code **)(*DAT_100bed3c + 0x14))
                               (DAT_100bed3c,&DAT_10025c88,DAT_100bed40,&DAT_10025c98,0x1000000,0),
            iVar2 != 0)) {
      puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar1 = thunk_FUN_10003470(iVar2);
      (*(code *)*puVar3)(s_Windowed_Mode_Blit_failed___s__1001caa8,pcVar1);
      return;
    }
  }
  return;
}

