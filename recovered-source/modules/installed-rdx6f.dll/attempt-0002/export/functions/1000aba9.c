/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000aba9 FUN_1000aba9
 * Signature and identifiers may be inferred. Body: 1000aba9-1000acfb
 * Decompiler message: 
 */

void __cdecl FUN_1000aba9(DWORD param_1)

{
  undefined4 *puVar1;
  DWORD *pDVar2;
  DWORD DVar3;
  size_t sVar4;
  HANDLE hFile;
  int iVar5;
  uint *_Dest;
  undefined1 auStackY_1e3 [7];
  LPCVOID lpBuffer;
  LPOVERLAPPED lpOverlapped;
  uint local_1a8 [65];
  uint local_a4 [40];
  
  iVar5 = 0;
  pDVar2 = &DAT_10020a08;
  do {
    if (param_1 == *pDVar2) break;
    pDVar2 = pDVar2 + 2;
    iVar5 = iVar5 + 1;
  } while (pDVar2 < &DAT_10020a98);
  if (param_1 == (&DAT_10020a08)[iVar5 * 2]) {
    if ((DAT_100deb58 == 1) || ((DAT_100deb58 == 0 && (DAT_100deb5c == 1)))) {
      pDVar2 = &param_1;
      puVar1 = (undefined4 *)(iVar5 * 8 + 0x10020a0c);
      lpOverlapped = (LPOVERLAPPED)0x0;
      sVar4 = _strlen((char *)*puVar1);
      lpBuffer = (LPCVOID)*puVar1;
      hFile = GetStdHandle(0xfffffff4);
      WriteFile(hFile,lpBuffer,sVar4,pDVar2,lpOverlapped);
    }
    else if (param_1 != 0xfc) {
      DVar3 = GetModuleFileNameA((HMODULE)0x0,(LPSTR)local_1a8,0x104);
      if (DVar3 == 0) {
        FUN_1000b6f0(local_1a8,(uint *)"<program name unknown>");
      }
      _Dest = local_1a8;
      sVar4 = _strlen((char *)local_1a8);
      if (0x3c < sVar4 + 1) {
        sVar4 = _strlen((char *)local_1a8);
        _Dest = (uint *)(auStackY_1e3 + sVar4);
        _strncpy((char *)_Dest,"...",3);
      }
      FUN_1000b6f0(local_a4,(uint *)"Runtime Error!\n\nProgram: ");
      FUN_1000b700(local_a4,_Dest);
      FUN_1000b700(local_a4,(uint *)&DAT_10019cd0);
      FUN_1000b700(local_a4,*(uint **)(iVar5 * 8 + 0x10020a0c));
      auStackY_1e3._3_4_ = 0x1000accd;
      FUN_1000d035(local_a4,"Microsoft Visual C++ Runtime Library",0x12010);
    }
  }
  return;
}

