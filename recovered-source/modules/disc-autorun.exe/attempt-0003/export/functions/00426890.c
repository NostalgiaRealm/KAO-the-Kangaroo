/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426890 reviewed_launcher_00426890
 * Signature and identifiers may be inferred. Body: 00426890-00426904
 * Decompiler message: 
 */

void reviewed_launcher_00426890(int *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  
  if ((*(char *)((int)param_1 + 0x4d) == '\x01') && (*(char *)((int)param_1 + 0x1fa) == '\x02')) {
    iVar2 = GetSystemMetrics(0x15);
    if ((int)*(short *)(param_2 + 8) < param_1[0xe] - iVar2) {
      (**(code **)(*param_1 + 0xb0))();
      FUN_0042c900(param_1,'\0',-1);
      return;
    }
  }
  FUN_0042d674(param_1,param_2);
  bVar1 = FUN_0042c4c8(param_1);
  if (bVar1) {
    piVar3 = FUN_00441ec4(param_1);
    if ((piVar3 != (int *)0x0) && (param_1 != (int *)piVar3[0x82])) {
      FUN_0042c4d8(param_1,'\0');
    }
  }
  return;
}

