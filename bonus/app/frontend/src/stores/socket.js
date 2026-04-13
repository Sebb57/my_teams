import { defineStore } from 'pinia';
import { ref, reactive } from 'vue';

export const useSocketStore = defineStore('socket', () => {
  const socket = ref(null);
  const isConnected = ref(false);
  const lastMessage = ref(null);
  const lastIncomingMessage = ref(null); // For real-time messages
  const currentUser = ref(localStorage.getItem('myTeams_user') || null);

  // Load saved context or default to null
  const savedContext = JSON.parse(localStorage.getItem('myTeams_context')) || {};
  const context = reactive({
    team_uuid: savedContext.team_uuid || null,
    channel_uuid: savedContext.channel_uuid || null,
    thread_uuid: savedContext.thread_uuid || null
  });

  // Queue for tracking pending context changes
  const contextChangeQueue = ref(null);
  const messageWaiters = ref([]);
  
  // Real-time listeners for incoming events
  const incomingMessageListeners = ref([]);

  function connect(username) {
    if (!username) return;
    localStorage.setItem('myTeams_user', username);
    currentUser.value = username;

    if (socket.value) socket.value.close();
    socket.value = new WebSocket(`ws://localhost:8000/ws/${username}`);
    
    socket.value.onopen = () => { 
      console.log("✅ WebSocket connected for user:", username);
      isConnected.value = true;
      syncContextWithServer();
    };

    socket.value.onmessage = (event) => { 
      try { 
        const message = JSON.parse(event.data);
        lastMessage.value = message;
        
        console.log(`[Socket] Received: ${message.message}`, message);
        
        // For real-time events like MSG_RECEIVED, notify incoming message listeners
        if (message.message === 'MSG_RECEIVED' || message.message === 'MSG' || 
            message.message === 'REPLY_CREATED' || message.message === 'REPLY') {
          lastIncomingMessage.value = message;
          notifyIncomingMessageListeners(message);
        }
        
        // Notify any waiting listeners for specific message types
        notifyMessageWaiters(message);
      } 
      catch (e) { 
        console.error("Parse error:", event.data); 
      }
    };

    socket.value.onclose = () => { isConnected.value = false; };
  }

  // Helper: Notify all waiters of a new message
  function notifyMessageWaiters(message) {
    const waitersToNotify = messageWaiters.value.filter(
      w => !w.predicate || w.predicate(message)
    );
    waitersToNotify.forEach(w => w.resolve(message));
    messageWaiters.value = messageWaiters.value.filter(
      w => !waitersToNotify.includes(w)
    );
  }

  // Helper: Notify incoming message listeners
  function notifyIncomingMessageListeners(message) {
    incomingMessageListeners.value.forEach(listener => {
      try {
        listener(message);
      } catch (e) {
        console.error("Error in incoming message listener:", e);
      }
    });
  }

  // Register a listener for incoming messages (real-time events)
  function onIncomingMessage(callback) {
    incomingMessageListeners.value.push(callback);
    // Return unsubscribe function
    return () => {
      incomingMessageListeners.value = incomingMessageListeners.value.filter(l => l !== callback);
    };
  }

  // Helper: Wait for a specific message matching a predicate
  function waitForMessage(predicate = null) {
    return new Promise((resolve) => {
      messageWaiters.value.push({ predicate, resolve });
    });
  }

  // Restore saved context on connection
  function syncContextWithServer() {
    if (context.team_uuid) {
      setContext(context.team_uuid, context.channel_uuid, context.thread_uuid);
    }
  }

  // Improved setContext with proper async handling
  async function setContext(team = null, channel = null, thread = null) {
    // Mark this as a pending change
    contextChangeQueue.value = { team, channel, thread };
    
    // Update local context
    context.team_uuid = team;
    context.channel_uuid = channel;
    context.thread_uuid = thread;
    localStorage.setItem('myTeams_context', JSON.stringify(context));

    // Send context switch command to server
    const useCmd = `use|${[team, channel, thread].filter(Boolean).join('|')}`;
    execute(useCmd);
    
    // Wait for server to acknowledge the context change by returning any message
    // This ensures the server has processed the use| command
    await waitForMessage(() => true);
    
    // Subscribe to the new context entity
    if (team || channel || thread) {
      const subscribeCmd = `subscribe|${thread || channel || team}`;
      execute(subscribeCmd);
      // Give server a moment to process subscription
      await new Promise(r => setTimeout(r, 50));
    }

    // Mark change as complete
    contextChangeQueue.value = null;
    return true;
  }

  function logout() {
    execute("logout");
    if (socket.value) {
      socket.value.close();
      socket.value = null;
    }

    localStorage.clear();

    // Reset local state variables
    currentUser.value = null;
    isConnected.value = false;
    context.team_uuid = null;
    context.channel_uuid = null;
    context.thread_uuid = null;
    messageWaiters.value = [];
  }

  function execute(commandStr) {
    if (socket.value && socket.value.readyState === WebSocket.OPEN) {
      const cleanCommand = commandStr.startsWith('/') ? commandStr.substring(1) : commandStr;
      socket.value.send(cleanCommand);
    }
  }

  return { 
    socket,
    isConnected,
    lastMessage,
    lastIncomingMessage,
    currentUser,
    context,
    contextChangeQueue,
    connect,
    execute,
    logout,
    setContext,
    waitForMessage,
    onIncomingMessage
  };
});