/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004560d0 FUN_004560d0
 * Signature and identifiers may be inferred. Body: 004560d0-00456121
 * Decompiler message: 
 */

void FUN_004560d0(int *param_1,char param_2)

{
  char cVar1;
  int iVar2;
  WPARAM WVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  iVar2 = FUN_00455ddc((int)param_1,param_1[0x91],param_2,'\x01');
  if ((iVar2 != 0) && (iVar2 != param_1[0x91])) {
    cVar1 = FUN_00403020(param_1,extraout_EDX,extraout_ECX);
    if (cVar1 != '\0') {
      WVar3 = FUN_00455784(iVar2);
      FUN_00455020(param_1,WVar3);
      FUN_00403020(param_1,extraout_EDX_00,extraout_ECX_00);
    }
  }
  return;
}

