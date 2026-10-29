/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bb3c0 FUN_004bb3c0
 * Signature and identifiers may be inferred. Body: 004bb3c0-004bb503
 * Decompiler message: 
 */

undefined ** FUN_004bb3c0(void)

{
  bool bVar1;
  int *lpAddress;
  LPVOID pvVar2;
  undefined **ppuVar3;
  int iVar4;
  undefined **ppuVar5;
  
  if (DAT_004e0e98 == -1) {
    ppuVar5 = &PTR_LOOP_004e0e88;
  }
  else {
    ppuVar5 = (undefined **)CallDLL(DAT_00648118,0,0x2020);
    if (ppuVar5 == (undefined **)0x0) {
      return (undefined **)0x0;
    }
  }
  lpAddress = VirtualAlloc((LPVOID)0x0,0x400000,0x2000,4);
  if (lpAddress != (int *)0x0) {
    pvVar2 = VirtualAlloc(lpAddress,0x10000,0x1000,4);
    if (pvVar2 != (LPVOID)0x0) {
      if (ppuVar5 == &PTR_LOOP_004e0e88) {
        if (PTR_LOOP_004e0e88 == (undefined *)0x0) {
          PTR_LOOP_004e0e88 = (undefined *)&PTR_LOOP_004e0e88;
        }
        if (PTR_LOOP_004e0e8c == (undefined *)0x0) {
          PTR_LOOP_004e0e8c = (undefined *)&PTR_LOOP_004e0e88;
        }
      }
      else {
        *ppuVar5 = (undefined *)&PTR_LOOP_004e0e88;
        ppuVar5[1] = PTR_LOOP_004e0e8c;
        PTR_LOOP_004e0e8c = (undefined *)ppuVar5;
        *(undefined ***)ppuVar5[1] = ppuVar5;
      }
      ppuVar5[5] = (undefined *)(lpAddress + 0x100000);
      ppuVar3 = ppuVar5 + 6;
      ppuVar5[3] = (undefined *)(ppuVar5 + 0x26);
      ppuVar5[4] = (undefined *)lpAddress;
      ppuVar5[2] = (undefined *)ppuVar3;
      iVar4 = 0;
      do {
        bVar1 = 0xf < iVar4;
        iVar4 = iVar4 + 1;
        *ppuVar3 = (undefined *)((bVar1 - 1 & 0xf1) - 1);
        ppuVar3[1] = (undefined *)0xf1;
        ppuVar3 = ppuVar3 + 2;
      } while (iVar4 < 0x400);
      _memset(lpAddress,0,0x10000);
      for (; lpAddress < ppuVar5[4] + 0x10000; lpAddress = lpAddress + 0x400) {
        *(undefined1 *)(lpAddress + 0x3e) = 0xff;
        *lpAddress = (int)(lpAddress + 2);
        lpAddress[1] = 0xf0;
      }
      return ppuVar5;
    }
    CallDLL(lpAddress,0,0x8000);
  }
  if (ppuVar5 != &PTR_LOOP_004e0e88) {
    CallDLL(DAT_00648118,0,ppuVar5);
  }
  return (undefined **)0x0;
}

