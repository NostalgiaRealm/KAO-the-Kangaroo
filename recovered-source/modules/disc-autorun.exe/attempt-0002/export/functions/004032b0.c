/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004032b0 FUN_004032b0
 * Signature and identifiers may be inferred. Body: 004032b0-004033b2;004033d3-004033d8
 * Decompiler message: 
 */

undefined4 FUN_004032b0(void)

{
  DWORD DVar1;
  int iVar2;
  LONG LVar3;
  PEXCEPTION_RECORD pEVar4;
  LPVOID pvVar5;
  undefined4 uVar6;
  PEXCEPTION_RECORD in_stack_00000004;
  PCONTEXT in_stack_00000008;
  ULONG_PTR in_stack_0000000c;
  
  if ((in_stack_00000004->ExceptionFlags & 6) == 0) {
    pEVar4 = in_stack_00000004;
    if (in_stack_00000004->ExceptionCode != 0xeedfade) {
      FUN_00402d70();
      if (DAT_0047d00c == (code *)0x0) {
        return 1;
      }
      iVar2 = (*DAT_0047d00c)();
      if (iVar2 == 0) {
        return 1;
      }
      pEVar4 = in_stack_00000004;
      if (((in_stack_00000004->ExceptionCode != 0xeefface) &&
          (FUN_004031d0(iVar2,in_stack_0000000c), pEVar4 = in_stack_00000004, DAT_0047b00c != 0)) &&
         (DAT_0047b008 == '\0')) {
        LVar3 = UnhandledExceptionFilter((_EXCEPTION_POINTERS *)&stack0x00000004);
        if (LVar3 == 0) {
          return 1;
        }
        goto LAB_00403364;
      }
    }
    in_stack_00000004 = pEVar4;
    if (((DAT_0047b00c < 2) || (DAT_0047b008 != '\0')) ||
       (LVar3 = UnhandledExceptionFilter((_EXCEPTION_POINTERS *)&stack0x00000004), LVar3 != 0)) {
LAB_00403364:
      in_stack_00000004->ExceptionFlags = in_stack_00000004->ExceptionFlags | 2;
      RtlUnwind(in_stack_00000008,(PVOID)0x403387,in_stack_00000004,(PVOID)0x0);
      pvVar5 = FUN_004062d0();
      *(undefined1 **)pvVar5 = &stack0xffffffdc;
      DVar1 = in_stack_00000008->Dr0;
      in_stack_00000008->Dr0 = (DWORD)&LAB_004033b3;
      FUN_00403218();
                    /* WARNING: Could not recover jumptable at 0x004033b1. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar6 = (*(code *)(DVar1 + 5))();
      return uVar6;
    }
  }
  return 1;
}

