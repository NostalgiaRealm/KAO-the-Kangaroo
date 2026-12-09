/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00414838 FUN_00414838
 * Signature and identifiers may be inferred. Body: 00414838-004148c2
 * Decompiler message: 
 */

void FUN_00414838(int *param_1,uint *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  bool bVar3;
  uint *local_14;
  undefined1 local_10;
  
  bVar3 = &stack0x00000000 == (undefined1 *)0x14;
  FUN_00403e78((uint *)param_1[2],param_2);
  if (!bVar3) {
    if (param_2 != (uint *)0x0) {
      uVar2 = FUN_00408294((char *)param_2);
      if ((char)uVar2 == '\0') {
        local_10 = 0xb;
        local_14 = param_2;
        uVar2 = FUN_0040b16c((int)&DAT_0040e0d0,'\x01',(undefined4 *)PTR_PTR_0047cbec,0,&local_14);
        FUN_0040359c(uVar2);
      }
    }
    piVar1 = (int *)param_1[1];
    if (piVar1 == (int *)0x0) {
      (**(code **)(*param_1 + 0x20))(param_1,0,param_1[2],param_2);
    }
    else {
      (**(code **)(*piVar1 + 0x20))(piVar1,param_1,param_1[2],param_2);
    }
    FUN_004149b8((int)param_1,'\0');
    FUN_004148c4((int)param_1,param_2);
    FUN_004149b8((int)param_1,'\x01');
  }
  return;
}

