import { defineStore } from 'pinia';
import { ref, reactive } from 'vue';

export const useSocketStore = defineStore('socket', () => {
  const socket = ref(null);
  const isConnected = ref(false);
  const lastMessage = ref(null);

  const currentUser = ref(localStorage.getItem('myTeams_user') || null);

  const context = reactive({
    team_uuid: null,
    channel_uuid: null,
    thread_uuid: null
  });

  function connect(username) {
    if (!username) return;
    
    // Save to disk
    localStorage.setItem('myTeams_user', username);
    currentUser.value = username;

    // Close existing if trying to reconnect
    if (socket.value) {
      socket.value.close();
    }
    
    // Connect to FastAPI bridge
    socket.value = new WebSocket(`ws://localhost:8000/ws/${username}`);
    
    socket.value.onopen = () => { 
      isConnected.value = true;
      console.log(`Successfully connected as ${username}`);
    };

    socket.value.onmessage = (event) => { 
      try {
        lastMessage.value = JSON.parse(event.data);
      } catch (e) {
        console.error("Failed to parse server message:", event.data);
      }
    };

    socket.value.onclose = () => { 
      isConnected.value = false;
      console.warn("WebSocket connection closed.");
    };
  }

  function logout() {
    localStorage.removeItem('myTeams_user');
    currentUser.value = null;
    if (socket.value) {
      socket.value.close();
    }
  }

  function execute(commandStr) {
    // Check if socket exists and is in the OPEN state (1)
    if (socket.value && socket.value.readyState === WebSocket.OPEN) {
      const cleanCommand = commandStr.startsWith('/') 
        ? commandStr.substring(1) 
        : commandStr;

      console.log("Outbound to C++:", cleanCommand);
      socket.value.send(cleanCommand);
    } else {
      console.warn("Socket not ready. Command queued/ignored:", commandStr);
    }
  }

  function setContext(team = null, channel = null, thread = null) {
    // Now context is defined, so this won't crash
    context.team_uuid = team;
    context.channel_uuid = channel;
    context.thread_uuid = thread;

    let cmd = 'use'; 
    if (team) cmd += ` "${team}"`;
    if (channel) cmd += ` "${channel}"`;
    if (thread) cmd += ` "${thread}"`;
    
    execute(cmd);
  }

  return { 
    socket, 
    isConnected, 
    lastMessage, 
    currentUser, 
    context,
    connect, 
    execute, 
    logout, 
    setContext 
  };
});