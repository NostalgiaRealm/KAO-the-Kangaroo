/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00413fe4 reviewed_launcher_00413fe4
 * Signature and identifiers may be inferred. Body: 00413fe4-00414088
 * Decompiler message: 
 */

void reviewed_launcher_00413fe4(int param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  char *pcStack_14;
  undefined1 uStack_10;
  char *pcStack_c;
  int iStack_8;
  
  pcStack_c = (char *)0x0;
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xffffffd4;
  FUN_00403b80((int *)&pcStack_c,param_2);
  iStack_8 = 0;
  if (*(int *)(param_1 + 0x1c) != 0) {
    iStack_8 = FUN_004147e8(*(int *)(param_1 + 0x1c),pcStack_c);
  }
  if (iStack_8 == 0) {
    if (*(short *)(param_1 + 0x52) != 0) {
      (**(code **)(param_1 + 0x50))
                (*(undefined4 *)(param_1 + 0x54),param_1,pcStack_c,&iStack_8,param_3);
    }
    if (iStack_8 == 0) {
      pcStack_14 = pcStack_c;
      uStack_10 = 0xb;
      uVar2 = 0;
      uVar1 = FUN_0040b16c((int)&DAT_0040de58,'\x01',(undefined4 *)PTR_PTR_0047cb2c,0,&pcStack_14);
      FUN_0040359c(uVar1);
    }
  }
  *in_FS_OFFSET = uVar2;
  FUN_00403ae8((int *)&pcStack_c);
  return;
}

