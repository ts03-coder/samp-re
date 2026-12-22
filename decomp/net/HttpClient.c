/*
 * Module: net/HttpClient (own)
 * Range: 0x10002490-0x10003000
 * Notes: "GET %s HTTP/1.0", "CHttpClient::ProcessURL"
 * Functions: 11
 */

/* ---- 10002490 CHttpClient::InitRequest  size=453  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CHttpClient::InitRequest(int param_1,char *param_2,char *param_3,char *param_4)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  uint uVar4;
  char *pcVar5;
  void *pvVar6;
  char *_Str;
  long lVar7;
  int in_ECX;
  uint uVar8;
  int iVar9;
  
  pcVar2 = param_2;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  pcVar2 = crt::malloc((size_t)(pcVar2 + (0x100 - (int)(param_2 + 1))));
  iVar9 = (int)pcVar2 - (int)param_2;
  do {
    cVar1 = *param_2;
    param_2[iVar9] = cVar1;
    param_2 = param_2 + 1;
  } while (cVar1 != '\0');
  *(int *)(in_ECX + 6) = param_1;
  pcVar3 = param_4;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  pcVar3 = crt::malloc((size_t)(pcVar3 + (1 - (int)(param_4 + 1))));
  *(char **)(in_ECX + 0x16) = pcVar3;
  do {
    cVar1 = *param_4;
    param_4 = param_4 + 1;
    *pcVar3 = cVar1;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  if (param_1 == 2) {
    pcVar3 = param_3;
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    pcVar3 = crt::malloc((size_t)(pcVar3 + (1 - (int)(param_3 + 1))));
    *(char **)(in_ECX + 0x12) = pcVar3;
    do {
      cVar1 = *param_3;
      param_3 = param_3 + 1;
      *pcVar3 = cVar1;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
  }
  pcVar3 = _strchr(pcVar2,0x2f);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = pcVar2 + -1;
    do {
      pcVar5 = pcVar3 + 1;
      pcVar3 = pcVar3 + 1;
    } while (*pcVar5 != '\0');
    pcVar3[0] = '/';
    pcVar3[1] = '\0';
    pcVar3 = _strchr(pcVar2,0x2f);
  }
  uVar4 = (int)pcVar3 - (int)pcVar2;
  pcVar5 = crt::malloc(uVar4 + 1);
  *(char **)(in_ECX + 10) = pcVar5;
  pcVar3 = pcVar2;
  for (uVar8 = uVar4 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
    *(undefined4 *)pcVar5 = *(undefined4 *)pcVar3;
    pcVar3 = pcVar3 + 4;
    pcVar5 = pcVar5 + 4;
  }
  for (uVar8 = uVar4 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
    *pcVar5 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    pcVar5 = pcVar5 + 1;
  }
  *(undefined1 *)(uVar4 + *(int *)(in_ECX + 10)) = 0;
  pcVar3 = pcVar2;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  pvVar6 = crt::malloc((size_t)(pcVar3 + (-uVar4 - (int)(pcVar2 + 1)) + 1));
  *(void **)(in_ECX + 0xe) = pvVar6;
  pcVar5 = _strchr(pcVar2,0x2f);
  pcVar3 = *(char **)(in_ECX + 0xe);
  do {
    cVar1 = *pcVar5;
    pcVar5 = pcVar5 + 1;
    *pcVar3 = cVar1;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  pcVar3 = _strchr(*(char **)(in_ECX + 10),0x3a);
  if (pcVar3 != (char *)0x0) {
    pcVar5 = pcVar3;
    do {
      cVar1 = *pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (cVar1 != '\0');
    _Str = crt::malloc((int)pcVar5 - (int)(pcVar3 + 1));
    pcVar5 = pcVar3 + 1;
    iVar9 = (int)_Str - (int)pcVar5;
    do {
      cVar1 = *pcVar5;
      pcVar5[iVar9] = cVar1;
      pcVar5 = pcVar5 + 1;
    } while (cVar1 != '\0');
    *pcVar3 = '\0';
    lVar7 = _atol(_Str);
    *(short *)(in_ECX + 4) = (short)lVar7;
    crt::free(_Str);
    crt::free(pcVar2);
    return;
  }
  *(undefined2 *)(in_ECX + 4) = 0x50;
  crt::free(pcVar2);
  return;
}

/* ---- 10002660 CHttpClient::Process  size=788  callers=1  [reversed] ----
 * strings: 'CONTENT-LENGTH:'; 'CONTENT-TYPE:'; 'text/html'; 'text/plain'
 */
/* samp-re: reversed */

void CHttpClient::Process(void)

{
  bool bVar1;
  bool bVar2;
  char cVar3;
  char *pcVar4;
  int *_Str;
  uint uVar5;
  int iVar6;
  char *_Str_00;
  long lVar7;
  SOCKET *in_ECX;
  uint uVar8;
  int iVar9;
  int *piVar10;
  int *piVar11;
  char *pcVar12;
  size_t local_11c;
  uint local_118;
  char local_110;
  undefined1 local_10f;
  undefined1 local_10e;
  undefined1 local_10d;
  char *local_10c;
  int *local_108;
  uint local_104;
  char local_100 [256];
  
  local_11c = 0;
  pcVar4 = crt::malloc(0x1000);
  local_10c = pcVar4;
  _Str = crt::malloc(1);
  bVar1 = false;
  bVar2 = false;
  local_104 = 0;
  local_118 = 0;
  uVar5 = recv(*in_ECX,pcVar4,0x1000,0);
  while (0 < (int)uVar5) {
    local_11c = local_11c + uVar5;
    _Str = crt::Realloc(_Str,local_11c + 1);
    pcVar4 = local_10c;
    pcVar12 = (char *)((int)_Str + (local_11c - uVar5));
    for (uVar8 = uVar5 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
      *(undefined4 *)pcVar12 = *(undefined4 *)pcVar4;
      pcVar4 = pcVar4 + 4;
      pcVar12 = pcVar12 + 4;
    }
    for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
      *pcVar12 = *pcVar4;
      pcVar4 = pcVar4 + 1;
      pcVar12 = pcVar12 + 1;
    }
    if (bVar1) {
LAB_10002845:
      if (bVar2) {
LAB_10002851:
        if ((int)local_118 <= (int)local_11c) break;
      }
    }
    else {
      pcVar4 = _strstr((char *)_Str,"\r\n\r\n");
      if ((pcVar4 != (char *)0x0) || (pcVar4 = _strstr((char *)_Str,"\n\n"), pcVar4 != (char *)0x0))
      {
        uVar5 = (int)pcVar4 - (int)_Str;
        bVar1 = true;
        local_104 = uVar5;
        local_108 = crt::malloc(uVar5 + 1);
        piVar10 = _Str;
        piVar11 = local_108;
        for (uVar8 = uVar5 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
          *piVar11 = *piVar10;
          piVar10 = piVar10 + 1;
          piVar11 = piVar11 + 1;
        }
        for (uVar8 = uVar5 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
          *(char *)piVar11 = (char)*piVar10;
          piVar10 = (int *)((int)piVar10 + 1);
          piVar11 = (int *)((int)piVar11 + 1);
        }
        *(undefined1 *)((int)local_108 + uVar5) = 0;
        if (*(char *)(uVar5 + (int)_Str) == '\n') {
          iVar9 = -2;
          iVar6 = uVar5 + 2;
        }
        else {
          iVar9 = -4;
          iVar6 = uVar5 + 4;
        }
        local_11c = local_11c + (iVar9 - uVar5);
        _memmove(_Str,(void *)(iVar6 + (int)_Str),local_11c);
        iVar6 = util::StrStrI(local_108,"CONTENT-LENGTH:");
        if (iVar6 == 0) goto LAB_10002845;
        iVar9 = iVar6 + 0x10;
        bVar2 = true;
        cVar3 = *(char *)(iVar6 + 0x10);
        while ((cVar3 != '\n' && (cVar3 != '\0'))) {
          pcVar4 = (char *)(iVar9 + 1);
          iVar9 = iVar9 + 1;
          local_118 = local_118 + 1;
          cVar3 = *pcVar4;
        }
        _Str_00 = crt::malloc(local_118 + 1);
        pcVar4 = (char *)(iVar9 - local_118);
        pcVar12 = _Str_00;
        for (uVar5 = local_118 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
          *(undefined4 *)pcVar12 = *(undefined4 *)pcVar4;
          pcVar4 = pcVar4 + 4;
          pcVar12 = pcVar12 + 4;
        }
        for (uVar5 = local_118 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
          *pcVar12 = *pcVar4;
          pcVar4 = pcVar4 + 1;
          pcVar12 = pcVar12 + 1;
        }
        if (_Str_00[local_118 - 1] == '\r') {
          _Str_00[local_118 - 1] = '\0';
        }
        else {
          _Str_00[local_118] = '\0';
        }
        local_118 = _atol(_Str_00);
        crt::free(_Str_00);
        if (500000 < (int)local_118) {
          closesocket(*in_ECX);
          *(undefined4 *)((int)in_ECX + 0x32) = 5;
          return;
        }
        goto LAB_10002851;
      }
    }
    uVar5 = recv(*in_ECX,local_10c,0x1000,0);
  }
  closesocket(*in_ECX);
  *(undefined1 *)(local_11c + (int)_Str) = 0;
  crt::free(local_10c);
  piVar10 = local_108;
  if ((bVar1) && (*local_108 == 0x50545448)) {
    local_110 = *(char *)((int)local_108 + 9);
    local_10f = *(undefined1 *)((int)local_108 + 10);
    local_10e = *(undefined1 *)((int)local_108 + 0xb);
    local_10d = 0;
    lVar7 = _atol(&local_110);
    *(size_t *)((int)in_ECX + 0x26) = local_11c;
    *(uint *)((int)in_ECX + 0x22) = local_104;
    *(long *)((int)in_ECX + 0x2a) = lVar7;
    *(int **)((int)in_ECX + 0x1a) = piVar10;
    *(int **)((int)in_ECX + 0x1e) = _Str;
    *(undefined4 *)((int)in_ECX + 0x2e) = 2;
    cVar3 = GetHeaderValue("CONTENT-TYPE:",local_100,0x100);
    if (cVar3 == '\x01') {
      pcVar4 = _strstr(local_100,"text/html");
      if (pcVar4 == (char *)0x0) {
        pcVar4 = _strstr(local_100,"text/plain");
        *(uint *)((int)in_ECX + 0x2e) = (uint)(pcVar4 != (char *)0x0);
        return;
      }
      *(undefined4 *)((int)in_ECX + 0x2e) = 2;
      return;
    }
  }
  else {
    *(undefined4 *)((int)in_ECX + 0x32) = 6;
  }
  return;
}

/* ---- 10002980 CHttpClient::Connect  size=192  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CHttpClient::Connect(char *param_1,u_short param_2)

{
  short sVar1;
  u_short uVar2;
  hostent *phVar3;
  SOCKET s;
  int iVar4;
  SOCKET *in_ECX;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  sockaddr local_10;
  
  phVar3 = gethostbyname(param_1);
  if (phVar3 == (hostent *)0x0) {
    *(undefined4 *)((int)in_ECX + 0x32) = 1;
    return 0;
  }
  local_10.sa_data[2] = '\0';
  local_10.sa_data[3] = '\0';
  local_10.sa_data[4] = '\0';
  local_10.sa_data[5] = '\0';
  local_10.sa_data[6] = '\0';
  local_10.sa_data[7] = '\0';
  local_10.sa_data[8] = '\0';
  local_10.sa_data[9] = '\0';
  local_10.sa_data[10] = '\0';
  local_10.sa_data[0xb] = '\0';
  local_10.sa_data[0xc] = '\0';
  local_10.sa_data[0xd] = '\0';
  sVar1 = phVar3->h_length;
  pcVar6 = *phVar3->h_addr_list;
  pcVar7 = local_10.sa_data + 2;
  for (uVar5 = (uint)(int)sVar1 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar5 = (int)sVar1 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar7 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar7 = pcVar7 + 1;
  }
  local_10.sa_data[0] = '\0';
  local_10.sa_data[1] = '\0';
  local_10.sa_family = phVar3->h_addrtype;
  uVar2 = htons(param_2);
  local_10.sa_data[0] = (char)uVar2;
  local_10.sa_data[1] = (char)(uVar2 >> 8);
  s = socket(2,1,0);
  *in_ECX = s;
  if ((int)s < 0) {
    *(undefined4 *)((int)in_ECX + 0x32) = 2;
    return 0;
  }
  iVar4 = connect(s,&local_10,0x10);
  if (iVar4 < 0) {
    closesocket(*in_ECX);
    *(undefined4 *)((int)in_ECX + 0x32) = 3;
    return 0;
  }
  return 1;
}

/* ---- 10002a40 CHttpClient::Request  size=473  callers=1  [reversed] ----
 * strings: 'SAMP/0.2.0'; 'HEAD %s HTTP/1.0\nAccept: */*\nUser-Agent: %s\nReferer: http://%s\nHost: %s\n\n; 'SAMP/0.2.0'; 'POST %s HTTP/1.0\nAccept: */*\nUser-Agent: %s\nReferer: http://%s\nHost: %s\nCo; 'SAMP/0.2.0'; 'GET %s HTTP/1.0\nAccept: */*\nUser-Agent: %s\nReferer: http://%s\nHost: %s\n\n'
 */
/* samp-re: reversed */

void CHttpClient::Request(void)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  SOCKET SVar5;
  char cVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  SOCKET *_Dest;
  char *pcVar10;
  SOCKET *pSVar11;
  int iVar12;
  SOCKET *in_ECX;
  
  cVar6 = Connect(*(undefined4 *)((int)in_ECX + 10),(short)in_ECX[1]);
  if (cVar6 != '\0') {
    iVar12 = *(int *)((int)in_ECX + 6);
    if (iVar12 == 1) {
      pcVar7 = *(char **)((int)in_ECX + 0xe);
      pcVar1 = pcVar7 + 1;
      do {
        cVar6 = *pcVar7;
        pcVar7 = pcVar7 + 1;
      } while (cVar6 != '\0');
      pcVar8 = *(char **)((int)in_ECX + 10);
      pcVar2 = pcVar8 + 1;
      do {
        cVar6 = *pcVar8;
        pcVar8 = pcVar8 + 1;
      } while (cVar6 != '\0');
      pcVar9 = *(char **)((int)in_ECX + 0x16);
      pcVar3 = pcVar9 + 1;
      do {
        cVar6 = *pcVar9;
        pcVar9 = pcVar9 + 1;
      } while (cVar6 != '\0');
      _Dest = crt::malloc((size_t)(pcVar7 + (int)(pcVar8 + (int)(pcVar9 + (((-(int)pcVar3 -
                                                                            (int)pcVar2) + 0x51) -
                                                                          (int)pcVar1)))));
      PrintStats((char *)_Dest,
                 "GET %s HTTP/1.0\r\nAccept: */*\r\nUser-Agent: %s\r\nReferer: http://%s\r\nHost: %s\r\n\r\n"
                 ,*(undefined4 *)((int)in_ECX + 0xe),"SAMP/0.2.0",
                 *(undefined4 *)((int)in_ECX + 0x16),*(undefined4 *)((int)in_ECX + 10));
    }
    else if (iVar12 == 2) {
      pcVar7 = *(char **)((int)in_ECX + 0x12);
      pcVar1 = pcVar7 + 1;
      do {
        cVar6 = *pcVar7;
        pcVar7 = pcVar7 + 1;
      } while (cVar6 != '\0');
      pcVar8 = *(char **)((int)in_ECX + 0xe);
      pcVar2 = pcVar8 + 1;
      do {
        cVar6 = *pcVar8;
        pcVar8 = pcVar8 + 1;
      } while (cVar6 != '\0');
      pcVar9 = *(char **)((int)in_ECX + 10);
      pcVar3 = pcVar9 + 1;
      do {
        cVar6 = *pcVar9;
        pcVar9 = pcVar9 + 1;
      } while (cVar6 != '\0');
      pcVar10 = *(char **)((int)in_ECX + 0x16);
      pcVar4 = pcVar10 + 1;
      do {
        cVar6 = *pcVar10;
        pcVar10 = pcVar10 + 1;
      } while (cVar6 != '\0');
      _Dest = crt::malloc((size_t)(pcVar7 + (int)(pcVar8 + (int)(pcVar9 + (int)(pcVar10 +
                                                                               ((((-(int)pcVar4 -
                                                                                  (int)pcVar3) -
                                                                                 (int)pcVar2) + 0xa1
                                                                                ) - (int)pcVar1)))))
                         );
      pcVar1 = *(char **)((int)in_ECX + 0x12);
      pcVar7 = pcVar1;
      do {
        cVar6 = *pcVar7;
        pcVar7 = pcVar7 + 1;
      } while (cVar6 != '\0');
      PrintStats((char *)_Dest,
                 "POST %s HTTP/1.0\r\nAccept: */*\r\nUser-Agent: %s\r\nReferer: http://%s\r\nHost: %s\r\nContent-type: application/x-www-form-urlencoded\r\nContent-length: %u\r\n\r\n%s"
                 ,*(undefined4 *)((int)in_ECX + 0xe),"SAMP/0.2.0",
                 *(undefined4 *)((int)in_ECX + 0x16),*(undefined4 *)((int)in_ECX + 10),
                 (int)pcVar7 - (int)(pcVar1 + 1),pcVar1);
    }
    else {
      _Dest = in_ECX;
      if (iVar12 == 3) {
        pcVar7 = *(char **)((int)in_ECX + 0xe);
        pcVar1 = pcVar7 + 1;
        do {
          cVar6 = *pcVar7;
          pcVar7 = pcVar7 + 1;
        } while (cVar6 != '\0');
        pcVar8 = *(char **)((int)in_ECX + 10);
        pcVar2 = pcVar8 + 1;
        do {
          cVar6 = *pcVar8;
          pcVar8 = pcVar8 + 1;
        } while (cVar6 != '\0');
        pcVar9 = *(char **)((int)in_ECX + 0x16);
        pcVar3 = pcVar9 + 1;
        do {
          cVar6 = *pcVar9;
          pcVar9 = pcVar9 + 1;
        } while (cVar6 != '\0');
        _Dest = crt::malloc((size_t)(pcVar7 + (int)(pcVar8 + (int)(pcVar9 + (((-(int)pcVar3 -
                                                                              (int)pcVar2) + 0x52) -
                                                                            (int)pcVar1)))));
        PrintStats((char *)_Dest,
                   "HEAD %s HTTP/1.0\r\nAccept: */*\r\nUser-Agent: %s\r\nReferer: http://%s\r\nHost: %s\r\n\r\n"
                   ,*(undefined4 *)((int)in_ECX + 0xe),"SAMP/0.2.0",
                   *(undefined4 *)((int)in_ECX + 0x16),*(undefined4 *)((int)in_ECX + 10));
      }
    }
    pSVar11 = _Dest;
    do {
      SVar5 = *pSVar11;
      pSVar11 = (SOCKET *)((int)pSVar11 + 1);
    } while ((char)SVar5 != '\0');
    iVar12 = send(*in_ECX,(char *)_Dest,(int)pSVar11 - ((int)_Dest + 1),0);
    if (-1 < iVar12) {
      crt::free(_Dest);
      Process();
      return;
    }
    *(undefined4 *)((int)in_ECX + 0x32) = 4;
    crt::free(_Dest);
  }
  return;
}

/* ---- 10002c20 CHttpClient::ProcessURL  size=60  callers=1  [reversed] ----
 * strings: 'CHttpClient::ProcessURL %s\n'
 */
/* samp-re: reversed */

undefined4
CHttpClient::ProcessURL(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int in_ECX;
  
  _printf("CHttpClient::ProcessURL %s\n",param_2);
  InitRequest(param_1,param_2,param_3,param_4);
  Request();
  return *(undefined4 *)(in_ECX + 0x32);
}

/* ---- 10002d10 CGame::GetCamera  size=4  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CGame::GetCamera(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 4);
}

/* ---- 10002d50 CLocalPlayer::GetPlayerPed  size=3  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CLocalPlayer::GetPlayerPed(void)

{
  undefined4 *in_ECX;
  
  return *in_ECX;
}

/* ---- 10002dc0 CObjectPool::GetAt  size=37  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObjectPool::GetAt(ushort param_1)

{
  int in_ECX;
  
  if ((param_1 < 0x3e9) && (*(int *)(in_ECX + 4 + (uint)param_1 * 4) != 0)) {
    return *(undefined4 *)(in_ECX + 0xfa4 + (uint)param_1 * 4);
  }
  return 0;
}

/* ---- 10002df0 CNetGame::GetObjectPool  size=10  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::GetObjectPool(CNetGame *this)

{
  return;
}

/* ---- 10002e70 CLocalPlayer::ResetAllSyncAttributes  size=264  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::ResetAllSyncAttributes(void)

{
  DWORD DVar1;
  undefined4 *in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  *(undefined4 *)((int)in_ECX + 0x17d) = 0;
  *(undefined4 *)((int)in_ECX + 0x2fa) = 0;
  *(undefined4 *)((int)in_ECX + 0x302) = 0;
  *(undefined4 *)((int)in_ECX + 0x2fe) = 0;
  *(undefined1 *)((int)in_ECX + 0x1cf) = 0;
  *(undefined2 *)((int)in_ECX + 0xfe) = 0xffff;
  in_ECX[0x74] = 0;
  *(undefined2 *)(in_ECX + 0xc6) = 0xffff;
  *(undefined2 *)((int)in_ECX + 0x11f) = 0xffff;
  *(undefined2 *)((int)in_ECX + 0x121) = 0xffff;
  *(undefined2 *)((int)in_ECX + 0x123) = 0xffff;
  *(undefined4 *)((int)in_ECX + 299) = 0;
  *(undefined4 *)((int)in_ECX + 0x12f) = 0;
  *(undefined4 *)((int)in_ECX + 0x133) = 0;
  *(undefined4 *)((int)in_ECX + 0x43) = 0;
  *(undefined4 *)((int)in_ECX + 0x47) = 0;
  *(undefined4 *)((int)in_ECX + 0x4b) = 0;
  *(undefined4 *)((int)in_ECX + 0x4f) = 0;
  *(undefined4 *)((int)in_ECX + 0x53) = 0;
  *(undefined4 *)((int)in_ECX + 0x57) = 0;
  *(undefined4 *)((int)in_ECX + 0x5b) = 0;
  *(undefined2 *)((int)in_ECX + 0x5f) = 0;
  *(undefined1 *)((int)in_ECX + 0x61) = 0;
  puVar3 = (undefined4 *)((int)in_ECX + 0x62);
  for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  puVar3 = in_ECX + 0x26;
  for (iVar2 = 0x11; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  puVar3 = in_ECX;
  for (iVar2 = 0xf; puVar4 = puVar3 + 1, iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0;
    puVar3 = puVar4;
  }
  *(undefined2 *)puVar4 = 0;
  *(undefined1 *)((int)puVar3 + 6) = 0;
  in_ECX[0x37] = 0;
  in_ECX[0x38] = 0;
  in_ECX[0x39] = 0;
  in_ECX[0x3a] = 0;
  in_ECX[0x3b] = 0;
  in_ECX[0x3c] = 0;
  in_ECX[0x40] = 0;
  in_ECX[0x41] = 0;
  *(undefined2 *)((int)in_ECX + 0x185) = 0xffff;
  *(undefined2 *)((int)in_ECX + 0x187) = 0xffff;
  DVar1 = GetTickCount();
  *(DWORD *)((int)in_ECX + 0x181) = DVar1;
  *(undefined1 *)((int)in_ECX + 0x189) = 0;
  DVar1 = GetTickCount();
  *(undefined4 *)((int)in_ECX + 0x2da) = 0;
  *(undefined4 *)((int)in_ECX + 0x2de) = 0;
  *(DWORD *)((int)in_ECX + 0x127) = DVar1;
  return;
}

/* ---- 10002f80 CLocalPlayer::ProcessHeadTracking  size=314  callers=1  [reversed] ----
 * strings: 'FollowPedSA'
 */
/* samp-re: reversed */

void CLocalPlayer::ProcessHeadTracking(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  DWORD DVar5;
  float *pfVar6;
  int *in_ECX;
  float local_4c;
  float local_48;
  float local_44;
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  float local_8;
  
  if (((*in_ECX != 0) &&
      (((g_pGame == 0 || (*(int *)(g_pGame + 0x59) != 0)) &&
       (iVar4 = CPlayerPed::GetStuffType(), iVar4 == 0)))) &&
     ((g_pObjEditA == 0 || (*(int *)(g_pObjEditA + 0x80) == 0)))) {
    CEntity::GetMatrix(local_40);
    DVar5 = GetTickCount();
    if (1000 < DVar5 - *(int *)((int)in_ECX + 0x137)) {
      pfVar6 = (float *)game::GetLocalCameraAim();
      fVar1 = *pfVar6;
      fVar2 = pfVar6[1];
      fVar3 = pfVar6[2];
      *(DWORD *)((int)in_ECX + 0x137) = DVar5;
      *(float *)((int)in_ECX + 299) = (fVar1 * 20.0 + local_10) - local_10;
      *(float *)((int)in_ECX + 0x12f) = (fVar2 * 20.0 + local_c) - local_c;
      *(float *)((int)in_ECX + 0x133) = (fVar3 * 20.0 + local_8) - local_8;
    }
    if (200 < DVar5 - *(int *)((int)in_ECX + 0x13b)) {
      local_4c = local_10 + *(float *)((int)in_ECX + 299);
      local_48 = local_c + *(float *)((int)in_ECX + 0x12f);
      local_44 = local_8 + *(float *)((int)in_ECX + 0x133);
      CPlayerPed::TaskFollow("FollowPedSA",0,2000,0xffffffff,&local_4c,0,0x3dcccccd,500,3,0);
      *(DWORD *)((int)in_ECX + 0x13b) = DVar5;
    }
  }
  return;
}

