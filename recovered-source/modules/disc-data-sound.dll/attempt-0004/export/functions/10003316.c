/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10003316 FUN_10003316
 * Signature and identifiers may be inferred. Body: 10003316-10003468
 * Decompiler message: 
 */

void __cdecl FUN_10003316(DWORD param_1)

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
  pDVar2 = &DAT_10007188;
  do {
    if (param_1 == *pDVar2) break;
    pDVar2 = pDVar2 + 2;
    iVar5 = iVar5 + 1;
  } while ((int)pDVar2 < 0x10007218);
  if (param_1 == (&DAT_10007188)[iVar5 * 2]) {
    if ((DAT_10007e80 == 1) || ((DAT_10007e80 == 0 && (DAT_10007e84 == 1)))) {
      pDVar2 = &param_1;
      puVar1 = (undefined4 *)(iVar5 * 8 + 0x1000718c);
      lpOverlapped = (LPOVERLAPPED)0x0;
      sVar4 = _strlen((char *)*puVar1);
      lpBuffer = (LPCVOID)*puVar1;
      hFile = GetStdHandle(0xfffffff4);
      WriteFile(hFile,lpBuffer,sVar4,pDVar2,lpOverlapped);
    }
    else if (param_1 != 0xfc) {
      DVar3 = GetModuleFileNameA((HMODULE)0x0,(LPSTR)local_1a8,0x104);
      if (DVar3 == 0) {
        FUN_10003f40(local_1a8,(uint *)"<program name unknown>");
      }
      _Dest = local_1a8;
      sVar4 = _strlen((char *)local_1a8);
      if (0x3c < sVar4 + 1) {
        sVar4 = _strlen((char *)local_1a8);
        _Dest = (uint *)(auStackY_1e3 + sVar4);
        _strncpy((char *)_Dest,"...",3);
      }
      FUN_10003f40(local_a4,(uint *)"Runtime Error!\n\nProgram: ");
      FUN_10003f50(local_a4,_Dest);
      FUN_10003f50(local_a4,(uint *)&DAT_10006410);
      FUN_10003f50(local_a4,*(uint **)(iVar5 * 8 + 0x1000718c));
      auStackY_1e3._3_4_ = 0x1000343a;
      FUN_10004765(local_a4,"Microsoft Visual C++ Runtime Library",0x12010);
    }
  }
  return;
}

