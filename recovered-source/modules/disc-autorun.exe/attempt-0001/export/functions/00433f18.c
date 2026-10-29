/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433f18 FUN_00433f18
 * Signature and identifiers may be inferred. Body: 00433f18-00433f5e
 * Decompiler message: 
 */

void FUN_00433f18(int param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = param_1;
  if (param_1 != *(int *)(*(int *)(param_1 + 0x1c) + 100)) {
    iVar2 = *(int *)(param_1 + 0x14);
  }
  if (*(char *)(iVar2 + 0x10) != '\x01') {
    if (*(char *)(iVar2 + 0x10) == '\x02') {
      FUN_00433fcc(param_1,'\x02');
    }
    else {
      piVar1 = FUN_0040b074((int *)&DAT_004072f0,'\x01',(undefined4 *)0x0);
      FUN_0040359c(piVar1);
    }
    return;
  }
  FUN_00433fcc(param_1,'\x01');
  return;
}

