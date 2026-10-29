/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004375e8 FUN_004375e8
 * Signature and identifiers may be inferred. Body: 004375e8-0043764d
 * Decompiler message: 
 */

void FUN_004375e8(int *param_1,uint *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined1 in_ZF;
  
  FUN_00403e78(param_2,(uint *)param_1[0x15]);
  if (!(bool)in_ZF) {
    iVar4 = *(int *)(param_1[0x10] + 8);
    if (-1 < iVar4 + -1) {
      iVar3 = 0;
      do {
        piVar1 = (int *)FUN_0040f860((undefined4 *)param_1[0x10],iVar3);
        uVar2 = FUN_00402fbc(piVar1,(int)&PTR_reviewed_launcher_00414af4_00436ea8);
        if ((char)uVar2 != '\0') {
          piVar1 = (int *)FUN_0040f860((undefined4 *)param_1[0x10],iVar3);
          (**(code **)(*piVar1 + 0x40))(piVar1,param_2);
        }
        iVar3 = iVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    FUN_00403b3c(param_1 + 0x15,param_2);
    (**(code **)(*param_1 + 0x30))();
  }
  return;
}

