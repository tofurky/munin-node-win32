/* This file is part of munin-node-win32
 * Copyright (C) 2006-2007 Jory Stone (jcsston@jory.info)
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 */

#include "StdAfx.h"
#include "JCSocket.h"

int JCSocket::m_RefCount = 0;

JCSocket::JCSocket()
{
  WSADATA wd;

  if (++m_RefCount == 1)
  {
    ::WSAStartup(0x0202, &wd);
  }
  memset(&m_Address, 0, sizeof(m_Address));
  memset(&m_FromAddress, 0, sizeof(m_FromAddress));
  m_hSocket = NULL;
  m_ProtocolType = TCP;
}


JCSocket::~JCSocket()
{
  Close();

  if( --m_RefCount == 0 )
  {
    ::WSACleanup();
  }
}


bool JCSocket::Create( int af, ProtocolType type )
{
  m_ProtocolType = type;
  m_Address.ss_family = af;

  switch (type) 
  {
    case TCP:
      m_hSocket = ::socket( af, SOCK_STREAM, IPPROTO_TCP );
      break;
    case UDP:
      m_hSocket = ::socket( af, SOCK_DGRAM, IPPROTO_UDP );
      break;
    default:
      assert(false);
  };

  if( m_hSocket == INVALID_SOCKET )
  {
    return false;
  }
  else
  {
    return true;
  }
}


bool JCSocket::Connect( const char *host, int nPort )
{
  addrinfo hints, *res = NULL;
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = m_Address.ss_family;
  hints.ai_socktype = (m_ProtocolType == TCP) ? SOCK_STREAM : SOCK_DGRAM;

  char portStr[16];
  sprintf(portStr, "%d", nPort);

  if (getaddrinfo(host, portStr, &hints, &res) != 0) {
    return false;
  }

  bool connected = false;
  for (addrinfo *p = res; p != NULL; p = p->ai_next) {
    if (m_hSocket == INVALID_SOCKET || m_hSocket == NULL) {
      m_hSocket = ::socket(p->ai_family, p->ai_socktype, p->ai_protocol);
      if (m_hSocket == INVALID_SOCKET) continue;
    }

    if (::connect(m_hSocket, p->ai_addr, (int)p->ai_addrlen) != SOCKET_ERROR) {
      memcpy(&m_Address, p->ai_addr, p->ai_addrlen);
      connected = true;
      break;
    }
  }

  freeaddrinfo(res);
  return connected;
}


bool JCSocket::Bind(int nLocalPort, const char *address)
{
  addrinfo hints, *res = NULL;
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = m_Address.ss_family;
  hints.ai_socktype = (m_ProtocolType == TCP) ? SOCK_STREAM : SOCK_DGRAM;
  hints.ai_flags = AI_PASSIVE;

  char portStr[16];
  sprintf(portStr, "%d", nLocalPort);

  if (getaddrinfo(address, portStr, &hints, &res) != 0) {
    return false;
  }

  if (::bind(m_hSocket, res->ai_addr, (int)res->ai_addrlen) == SOCKET_ERROR) {
    freeaddrinfo(res);
    return false;
  }

  memcpy(&m_Address, res->ai_addr, res->ai_addrlen);
  freeaddrinfo(res);
  return true;
}


bool JCSocket::Accept( JCSocket *pSocket )
{
  if( pSocket == NULL )
  {
    return false;
  }

  int len = sizeof( pSocket->m_Address );
  memset( &pSocket->m_Address, 0, len );

  pSocket->m_hSocket = ::accept( m_hSocket, (sockaddr*)&pSocket->m_Address, &len );

  if( pSocket->m_hSocket == INVALID_SOCKET )
  {
    return false;
  }
  else
  {
    pSocket->m_ProtocolType = m_ProtocolType;
    return true;
  }
}


bool JCSocket::Listen( int nBackLog )
{
  if( ::listen( m_hSocket, nBackLog ) == SOCKET_ERROR )
  {
    return false;
  }
  else
  {
    return true;
  }
}


int JCSocket::Send( const void *pData, int nDataLen, int nFlags )
{
  return ::send( m_hSocket, (const char *)pData, nDataLen, nFlags );
}


int JCSocket::SendText( const char *pszText )
{
  return Send( pszText, (int)strlen( pszText ) );
}


int JCSocket::Recv( void *pData, int nDataLen, int nFlags )
{
  return ::recv( m_hSocket, (char *)pData, nDataLen, nFlags );
}


int JCSocket::RecvLine( char *pszBuf, int nLen, bool bEcho )
{
  int nCount = 0;
  int nRdLen;
  char ch = 0;

  while( ch != '\n' && nCount < nLen )
  {
    nRdLen = Recv( &ch, 1 );

    if( nRdLen == 0 || nRdLen == SOCKET_ERROR )
    {
      nCount = 0;
      break;
    }

    if( ch != '\n' && ch != '\r' )
    {
      pszBuf[nCount] = ch;
      nCount++;
    }

    if( bEcho )
    {
      Send( &ch, 1 );
    }
  }

  if( nCount != 0 )
  {
    pszBuf[nCount] = 0;
  }

  return nCount ? nCount : nRdLen;
}

int JCSocket::RecvFrom(void *pData, int nDataLen, int nFlags)
{
  int fromAddressLen = sizeof(m_FromAddress);
  return ::recvfrom( m_hSocket, (char *)pData, nDataLen, nFlags, (sockaddr *)&m_FromAddress, &fromAddressLen );
}

bool JCSocket::Shutdown( int nHow )
{
  return ::shutdown( m_hSocket, nHow ) == SOCKET_ERROR ? false : true;
}


bool JCSocket::Close( void )
{
  return ::closesocket( m_hSocket ) == SOCKET_ERROR ? false : true;
}

std::string JCSocket::GetIPAddress() const
{
  char ipAddress[NI_MAXHOST] = {0};
  if (getnameinfo((struct sockaddr*)&m_Address, sizeof(m_Address), 
                  ipAddress, sizeof(ipAddress), NULL, 0, NI_NUMERICHOST) == 0) {
    std::string ipStr(ipAddress);
    if (ipStr.rfind("::ffff:", 0) == 0) {
      ipStr = ipStr.substr(7); // strip IPv4-mapped IPv6 prefix
    }
    return ipStr;
  }
  return "unknown";
}
