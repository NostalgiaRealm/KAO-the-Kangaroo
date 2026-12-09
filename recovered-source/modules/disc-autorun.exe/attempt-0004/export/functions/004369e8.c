/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004369e8 FUN_004369e8
 * Signature and identifiers may be inferred. Body: 004369e8-00436ad2
 * Decompiler message: 
 */

void FUN_004369e8(void)

{
  byte *pbVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar3;
  byte local_38 [32];
  DWORD local_18;
  undefined1 local_14;
  undefined4 local_10;
  undefined1 local_c;
  DWORD local_8;
  undefined1 local_4;
  
  uVar3 = 0;
  local_18 = GetCurrentProcessId();
  local_14 = 0;
  pbVar1 = FUN_00408dd8(local_38,(byte *)"Delphi%.8X",&local_18,uVar3);
  DAT_0047d754 = GlobalAddAtomA((LPCSTR)pbVar1);
  uVar3 = 1;
  local_10 = DAT_0047d4d8;
  local_c = 0;
  local_8 = GetCurrentThreadId();
  local_4 = 0;
  pbVar1 = FUN_00408dd8(local_38,(byte *)"ControlOfs%.8X%.8X",&local_10,uVar3);
  DAT_0047d756 = GlobalAddAtomA((LPCSTR)pbVar1);
  DAT_0047d788 = FUN_0040fac8((int *)&DAT_0040e24c,'\x01',extraout_ECX);
  FUN_00436600();
  DAT_0047d748 = FUN_00436438((int *)&LAB_00429400,'\x01',extraout_ECX_00);
  piVar2 = FUN_00447fac((int *)&PTR_FUN_004416fc,'\x01',(int *)0x0);
  *(int **)PTR_DAT_0047cdc4 = piVar2;
  piVar2 = FUN_00448f38((int *)&PTR_FUN_004417d4,'\x01',(int *)0x0);
  *(int **)PTR_DAT_0047cc8c = piVar2;
  FUN_00441bb4();
  FUN_0044a884(*(int *)PTR_DAT_0047cc8c,'\x01');
  FUN_0040f2bc((int)&DAT_004275d4,0x4296c4,0x4296b4);
  return;
}

