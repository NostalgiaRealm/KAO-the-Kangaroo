/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100096bd FUN_100096bd
 * Signature and identifiers may be inferred. Body: 100096bd-10009800
 * Decompiler message: 
 */

undefined ** FUN_100096bd(void)

{
  bool bVar1;
  int *lpAddress;
  LPVOID pvVar2;
  undefined **ppuVar3;
  int iVar4;
  undefined **lpMem;
  
  if (DAT_1001e8f0 == -1) {
    lpMem = &PTR_LOOP_1001e8e0;
  }
  else {
    lpMem = HeapAlloc(DAT_100e06ac,0,0x2020);
    if (lpMem == (undefined **)0x0) {
      return (undefined **)0x0;
    }
  }
  lpAddress = VirtualAlloc((LPVOID)0x0,0x400000,0x2000,4);
  if (lpAddress != (int *)0x0) {
    pvVar2 = VirtualAlloc(lpAddress,0x10000,0x1000,4);
    if (pvVar2 != (LPVOID)0x0) {
      if (lpMem == &PTR_LOOP_1001e8e0) {
        if (PTR_LOOP_1001e8e0 == (undefined *)0x0) {
          PTR_LOOP_1001e8e0 = (undefined *)&PTR_LOOP_1001e8e0;
        }
        if (PTR_LOOP_1001e8e4 == (undefined *)0x0) {
          PTR_LOOP_1001e8e4 = (undefined *)&PTR_LOOP_1001e8e0;
        }
      }
      else {
        *lpMem = (undefined *)&PTR_LOOP_1001e8e0;
        lpMem[1] = PTR_LOOP_1001e8e4;
        PTR_LOOP_1001e8e4 = (undefined *)lpMem;
        *(undefined ***)lpMem[1] = lpMem;
      }
      lpMem[5] = (undefined *)(lpAddress + 0x100000);
      ppuVar3 = lpMem + 6;
      lpMem[3] = (undefined *)(lpMem + 0x26);
      lpMem[4] = (undefined *)lpAddress;
      lpMem[2] = (undefined *)ppuVar3;
      iVar4 = 0;
      do {
        bVar1 = 0xf < iVar4;
        iVar4 = iVar4 + 1;
        *ppuVar3 = (undefined *)((bVar1 - 1 & 0xf1) - 1);
        ppuVar3[1] = (undefined *)0xf1;
        ppuVar3 = ppuVar3 + 2;
      } while (iVar4 < 0x400);
      _memset(lpAddress,0,0x10000);
      for (; lpAddress < lpMem[4] + 0x10000; lpAddress = lpAddress + 0x400) {
        *(undefined1 *)(lpAddress + 0x3e) = 0xff;
        *lpAddress = (int)(lpAddress + 2);
        lpAddress[1] = 0xf0;
      }
      return lpMem;
    }
    VirtualFree(lpAddress,0,0x8000);
  }
  if (lpMem != &PTR_LOOP_1001e8e0) {
    HeapFree(DAT_100e06ac,0,lpMem);
  }
  return (undefined **)0x0;
}

