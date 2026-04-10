import { defineStore } from 'pinia';
import { ref, reactive } from 'vue';

export const useSocketStore = defineStore('socket', () => {
  const socket = ref(null);
  const isConnected = ref(false);
  const lastMessage = ref(null);

  // Tracks the current /use state
  const context = reactive({
    team_uuid: null,
    channel_uuid: null,
    thread_uuid: null
  });

  function connect(username) {
    if (socket.value) socket.value.close();
    socket.value = new WebSocket(`ws://localhost:8000/ws/${username}`);
    
    socket.value.onopen = () => { isConnected.value = true; };
    socket.value.onmessage = (event) => { lastMessage.value = JSON.parse(event.data); };
    socket.value.onclose = () => {
        isConnected.value = false;
        lastMessage.value = { code: "500", message: "SERVER_DISCONNECTED" };
        console.warn("FastAPI closed the connection.");
    };
  }

  // Generic command sender
  function execute(commandStr) {
    if (socket.value && isConnected.value) {
      console.log("Sending to C++:", commandStr);
      socket.value.send(commandStr);
    }
  }

  // Context Management (/use)
  function setContext(team = null, channel = null, thread = null) {
    context.team_uuid = team;
    context.channel_uuid = channel;
    context.thread_uuid = thread;

    // Build the /use command string based on what is provided
    let cmd = '/use';
    if (team) cmd += ` "${team}"`;
    if (channel) cmd += ` "${channel}"`;
    if (thread) cmd += ` "${thread}"`;
    
    execute(cmd);
  }

  return { 
    socket, isConnected, lastMessage, context, 
    connect, execute, setContext 
  };
});