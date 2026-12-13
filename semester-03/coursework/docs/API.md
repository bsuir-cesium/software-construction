# TCP Messenger Server API Documentation

## Overview

The TCP Messenger Server is a multithreaded server that handles local messenger functionality including user authentication, chat management, and messaging. All communication uses a JSON-based protocol over TCP sockets.

## Connection Protocol

### Message Format

All messages are sent with a **length-prefixed** format:

1. **4 bytes** (big-endian unsigned integer) - Message length
2. **N bytes** - JSON payload (UTF-8 encoded)

### Connection Details

- **Protocol**: TCP
- **Default Port**: 8080
- **Encoding**: UTF-8
- **Format**: JSON

### Example: Sending a Message

```
[4 bytes: length = 45] + {"action":"register","username":"alice","password":"<example-password>"}
```

## Request Format

All requests must be JSON objects with an `action` field:

```json
{
  "action": "<action_name>",
  "<param1>": "<value1>",
  "<param2>": "<value2>",
  ...
}
```

## Response Format

### Success Response

```json
{
  "type": "<action_name>",
  "success": true,
  "data": {
    "<key1>": "<value1>",
    "<key2>": "<value2>",
    ...
  }
}
```

### Error Response

```json
{
  "type": "error",
  "success": false,
  "message": "<error_description>"
}
```

## Authentication

Most operations require authentication. You must first **register** a user and then **login** to establish an authenticated session. The session persists for the duration of the TCP connection.

## API Endpoints

### 1. Register User

Creates a new user account.

**Action**: `register`
**Authentication**: Not required

**Request**:
```json
{
  "action": "register",
  "username": "alice",
  "password": "<example-password>"
}
```

**Success Response**:
```json
{
  "type": "register",
  "success": true,
  "data": {
    "username": "alice"
  }
}
```

**Error Responses**:
- `"Username already exists"` - Username is taken
- `"Username and password cannot be empty"` - Missing or empty fields
- `"Missing username or password"` - Required fields not provided

---

### 2. Login

Authenticates a user and establishes a session.

**Action**: `login`
**Authentication**: Not required

**Request**:
```json
{
  "action": "login",
  "username": "alice",
  "password": "<example-password>"
}
```

**Success Response**:
```json
{
  "type": "login",
  "success": true,
  "data": {
    "username": "alice"
  }
}
```

**Error Responses**:
- `"Invalid username or password"` - Authentication failed
- `"Missing username or password"` - Required fields not provided

**Note**: After successful login, all subsequent requests in this connection are authenticated.

---

### 3. Create Chat

Creates a new chat room. The creator becomes the chat admin.

**Action**: `create_chat`
**Authentication**: Required

**Request**:
```json
{
  "action": "create_chat"
}
```

Or with custom secret code:
```json
{
  "action": "create_chat",
  "secret_code": "<example-code>"
}
```

**Success Response**:
```json
{
  "type": "create_chat",
  "success": true,
  "data": {
    "chat_id": "a1b2c3d4e5f6...",
    "secret_code": "<example-code>"
  }
}
```

**Response Fields**:
- `chat_id` - Unique identifier for the chat (use this for chat operations)
- `secret_code` - Code to share with others to join the chat (auto-generated if not provided)

**Error Responses**:
- `"Failed to create chat"` - Internal error
- `"Authentication required"` - Not logged in

---

### 4. Join Chat

Joins an existing chat using a secret code.

**Action**: `join_chat`
**Authentication**: Required

**Request**:
```json
{
  "action": "join_chat",
  "secret_code": "<example-code>"
}
```

**Success Response**:
```json
{
  "type": "join_chat",
  "success": true,
  "data": {
    "chat_id": "a1b2c3d4e5f6..."
  }
}
```

**Error Responses**:
- `"Invalid secret code"` - Secret code doesn't exist
- `"Already a member of this chat"` - User is already in the chat
- `"Missing secret_code"` - Required field not provided
- `"Authentication required"` - Not logged in

---

### 5. Leave Chat

Removes the current user from a chat.

**Action**: `leave_chat`
**Authentication**: Required

**Request**:
```json
{
  "action": "leave_chat",
  "chat_id": "a1b2c3d4e5f6..."
}
```

**Success Response**:
```json
{
  "type": "leave_chat",
  "success": true
}
```

**Error Responses**:
- `"Not a member of this chat"` - User is not in the chat
- `"Missing chat_id"` - Required field not provided
- `"Failed to leave chat"` - Internal error
- `"Authentication required"` - Not logged in

---

### 6. Delete Chat

Deletes a chat. Only the chat creator (admin) can delete a chat.

**Action**: `delete_chat`
**Authentication**: Required

**Request**:
```json
{
  "action": "delete_chat",
  "chat_id": "a1b2c3d4e5f6..."
}
```

**Success Response**:
```json
{
  "type": "delete_chat",
  "success": true
}
```

**Error Responses**:
- `"Failed to delete chat or insufficient permissions"` - User is not the chat creator
- `"Missing chat_id"` - Required field not provided
- `"Authentication required"` - Not logged in

---

### 7. List Chats

Returns all chats the current user is a member of.

**Action**: `list_chats`
**Authentication**: Required

**Request**:
```json
{
  "action": "list_chats"
}
```

**Success Response**:
```json
{
  "type": "list_chats",
  "success": true,
  "chats": [
    {
      "chat_id": "a1b2c3d4e5f6...",
      "secret_code": "<example-code>",
      "creator": "alice",
      "created_at": 1699123456
    },
    {
      "chat_id": "f6e5d4c3b2a1...",
      "secret_code": "<example-code>",
      "creator": "bob",
      "created_at": 1699123789
    }
  ]
}
```

**Response Fields**:
- `chat_id` - Unique identifier for the chat
- `secret_code` - Secret code to join the chat
- `creator` - Username of the chat creator (admin)
- `created_at` - Unix timestamp when the chat was created

**Error Responses**:
- `"Authentication required"` - Not logged in

---

### 8. List Members

Returns all members of a specific chat.

**Action**: `list_members`
**Authentication**: Required

**Request**:
```json
{
  "action": "list_members",
  "chat_id": "a1b2c3d4e5f6..."
}
```

**Success Response**:
```json
{
  "type": "list_members",
  "success": true,
  "members": [
    "alice",
    "bob",
    "charlie"
  ]
}
```

**Error Responses**:
- `"Not a member of this chat"` - User must be a member to list members
- `"Missing chat_id"` - Required field not provided
- `"Authentication required"` - Not logged in

---

### 9. Send Message

Sends a message to a chat.

**Action**: `send_message`
**Authentication**: Required

**Request**:
```json
{
  "action": "send_message",
  "chat_id": "a1b2c3d4e5f6...",
  "content": "Hello, everyone!"
}
```

**Success Response**:
```json
{
  "type": "send_message",
  "success": true,
  "data": {
    "message_id": "msg123abc456...",
    "chat_id": "a1b2c3d4e5f6..."
  }
}
```

**Response Fields**:
- `message_id` - Unique identifier for the message
- `chat_id` - ID of the chat where message was sent

**Error Responses**:
- `"Not a member of this chat"` - User must be a chat member
- `"Missing chat_id or content"` - Required fields not provided
- `"Authentication required"` - Not logged in

---

### 10. Delete Message

Deletes a message. Only the message sender can delete their own messages.

**Action**: `delete_message`
**Authentication**: Required

**Request**:
```json
{
  "action": "delete_message",
  "message_id": "msg123abc456..."
}
```

**Success Response**:
```json
{
  "type": "delete_message",
  "success": true
}
```

**Error Responses**:
- `"Failed to delete message or insufficient permissions"` - User is not the message sender
- `"Missing message_id"` - Required field not provided
- `"Authentication required"` - Not logged in

**Note**: Deleted messages are marked as deleted but remain in the database. They appear as `"[deleted]"` in message lists.

---

### 11. List Messages

Returns all messages in a chat (excluding deleted messages).

**Action**: `list_messages`
**Authentication**: Required

**Request**:
```json
{
  "action": "list_messages",
  "chat_id": "a1b2c3d4e5f6..."
}
```

**Success Response**:
```json
{
  "type": "list_messages",
  "success": true,
  "messages": [
    {
      "message_id": "msg123abc456...",
      "sender": "alice",
      "content": "Hello, everyone!",
      "timestamp": 1699123456
    },
    {
      "message_id": "msg789def012...",
      "sender": "bob",
      "content": "Hi there!",
      "timestamp": 1699123500
    }
  ]
}
```

**Response Fields**:
- `message_id` - Unique identifier for the message
- `sender` - Username of the message sender
- `content` - Message content
- `timestamp` - Unix timestamp when the message was sent

**Notes**:
- Messages are sorted by timestamp (oldest first)
- Deleted messages are not included in the list

**Error Responses**:
- `"Not a member of this chat"` - User must be a chat member
- `"Missing chat_id"` - Required field not provided
- `"Authentication required"` - Not logged in

---

## Usage Flow Example

### Typical Workflow

1. **Register a user**:
   ```json
   {"action":"register","username":"alice","password":"<example-password>"}
   ```

2. **Login**:
   ```json
   {"action":"login","username":"alice","password":"<example-password>"}
   ```

3. **Create a chat**:
   ```json
   {"action":"create_chat"}
   ```
   Save the `chat_id` and `secret_code` from the response.

4. **Share the secret code** with other users (out of band).

5. **Other users join**:
   ```json
   {"action":"login","username":"bob","password":"<example-password>"}
   ```
   ```json
   {"action":"join_chat","secret_code":"<example-code>"}
   ```

6. **Send messages**:
   ```json
   {"action":"send_message","chat_id":"a1b2c3...","content":"Hello!"}
   ```

7. **List messages**:
   ```json
   {"action":"list_messages","chat_id":"a1b2c3..."}
   ```

---

## Error Handling

All error responses follow this format:
```json
{
  "type": "error",
  "success": false,
  "message": "Error description"
}
```

Common error scenarios:
- **Not authenticated**: Most operations require login first
- **Invalid chat_id**: Chat doesn't exist or user is not a member
- **Invalid message_id**: Message doesn't exist or user didn't send it
- **Permission denied**: User doesn't have permission (e.g., deleting someone else's message)

---

## Notes

1. **Connection-based sessions**: Authentication is tied to the TCP connection. When you disconnect, you must login again on the next connection.

2. **Chat creator permissions**: Only the chat creator can delete the entire chat. Any user can leave a chat they're in.

3. **Message ownership**: Only the sender can delete their own messages.

4. **Secret codes**: Secret codes are auto-generated as 8-character alphanumeric strings if not provided when creating a chat.

5. **Message ordering**: Messages in `list_messages` are sorted by timestamp in ascending order (oldest first).

6. **Offline messages**: Messages are stored persistently and available when users reconnect.

7. **Thread safety**: The server handles multiple concurrent clients, each in its own thread.

---

## Testing

To test the server, you need a TCP client that can:
1. Connect to the server on the specified port
2. Send length-prefixed JSON messages (4-byte big-endian length + JSON)
3. Receive and parse length-prefixed JSON responses

You can create a simple test client in any language that supports TCP sockets and binary data handling.
