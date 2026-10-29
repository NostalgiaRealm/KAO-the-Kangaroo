/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040b22c FUN_0040b22c
 * Signature and identifiers may be inferred. Body: 0040b22c-0040b289
 * Decompiler message: 
 */

void FUN_0040b22c(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int local_10;
  undefined1 local_c;
  
  iVar1 = FUN_0040282c();
  for (iVar3 = 0; (iVar3 < 7 && (iVar1 != (&DAT_0047b204)[iVar3 * 2])); iVar3 = iVar3 + 1) {
  }
  if (iVar3 < 7) {
    piVar2 = FUN_0040b074((int *)&DAT_00407464,'\x01',(undefined4 *)(&DAT_0047b208)[iVar3 * 2]);
  }
  else {
    local_c = 0;
    local_10 = iVar1;
    piVar2 = (int *)FUN_0040b16c((int)&DAT_00407464,'\x01',(undefined4 *)PTR_PTR_0047cab0,0,
                                 &local_10);
  }
  piVar2[3] = iVar1;
  return;
}

