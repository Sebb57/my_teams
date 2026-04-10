FROM python:3.12-slim

# Set the working directory
WORKDIR /app

# Copy requirements first to leverage Docker caching
COPY requirements.txt .

# Fix: Use the local requirements.txt we just copied
RUN pip install --no-cache-dir --upgrade -r requirements.txt

# Copy the rest of the backend code
COPY . .

# Run the app
# Note: Since WORKDIR is /app, main.py is likely at the root of /app
# CMD ["fastapi", "run", "main.py", "--port", "8000"]
CMD ["uvicorn", "main:app", "--reload"]