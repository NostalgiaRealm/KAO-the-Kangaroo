/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b8d42 gap_routine_004b8d42
 * Signature and identifiers may be inferred. Body: 004b8d42-004b8d49
 * Decompiler message: 
 */

/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */

void __fastcall gap_routine_004b8d42(undefined4 param_1)

{
  int iVar1;
  code *pcVar2;
  undefined4 unaff_EBX;
  undefined1 *puVar3;
  int unaff_EBP;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  
  iVar1 = *(int *)(unaff_EBP + -0x18);
  *(int *)(iVar1 + -4) = unaff_EBP;
  *(undefined4 *)(iVar1 + -8) = 0xffffffff;
  *(undefined **)(iVar1 + -0xc) = &DAT_004c98a0;
  *(code **)(iVar1 + -0x10) = seh_registered_dispatcher_004b6fec;
  *(void **)(iVar1 + -0x14) = ExceptionList;
  ExceptionList = (void *)(iVar1 + -0x14);
  *(undefined4 *)(iVar1 + -0x18) = param_1;
  *(undefined4 *)(iVar1 + -0x1c) = param_1;
  *(undefined4 *)(iVar1 + -0x20) = unaff_EBX;
  *(undefined4 *)(iVar1 + -0x24) = unaff_ESI;
  puVar3 = (undefined1 *)(iVar1 + -0x28);
  *(undefined4 *)(iVar1 + -0x28) = unaff_EDI;
  *(int *)(iVar1 + -0x1c) = iVar1 + -0x28;
  *(undefined4 *)(iVar1 + -8) = 0;
  pcVar2 = DAT_00647c60;
  if (DAT_00647c60 != (code *)0x0) {
    *(undefined4 *)(iVar1 + -8) = 1;
    puVar3 = (undefined1 *)(iVar1 + -0x2c);
    *(undefined4 *)(iVar1 + -0x2c) = 0x4b70ff;
    (*pcVar2)();
    *(undefined4 *)(iVar1 + -8) = 0;
  }
  *(undefined4 *)(iVar1 + -8) = 0xffffffff;
  *(undefined4 *)(puVar3 + -4) = 0x4b7115;
  FUN_004bde5a();
  return;
}

