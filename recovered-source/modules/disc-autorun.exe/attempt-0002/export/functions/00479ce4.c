/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00479ce4 FUN_00479ce4
 * Signature and identifiers may be inferred. Body: 00479ce4-00479d37
 * Decompiler message: 
 */

undefined4 FUN_00479ce4(void)

{
  LRESULT LVar1;
  int iVar2;
  undefined4 uVar3;
  int in_stack_00000004;
  CHAR local_23 [31];
  
  GetClassNameA(*(HWND *)(in_stack_00000004 + 8),local_23,0x1e);
  LVar1 = SendMessageA(*(HWND *)(in_stack_00000004 + 8),0x8065,0,0);
  iVar2 = FUN_004087f0(local_23,"TMainMenu");
  if ((iVar2 == 0) && (LVar1 == 0x71a)) {
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

